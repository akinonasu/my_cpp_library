#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <ranges>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>
#include <utility>
#include <vector>

#define ALL(a) (a).begin(), (a).end()
using i32 = std::int32_t;
using i64 = std::int64_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i128 = __int128;
using u128 = unsigned __int128;

// valの符号を返す。正なら1、負なら-1、0は0を返す。
template <class T>
int sign(T val) {
    return (T(0) < val) - (val < T(0));
}

// 最小値・最大値を更新し、更新の有無を返す。比較と代入が O(1) なら時間・追加空間 O(1)。
template <class T, class U>
bool chmin(T& a, const U& b) {
    if (a > b) {
        a = b;
        return true;
    }
    return false;
}

template <class T, class U>
bool chmax(T& a, const U& b) {
    if (a < b) {
        a = b;
        return true;
    }
    return false;
}

template <class T, class U>
using common_int_t =
    std::conditional_t<std::is_signed_v<T> || std::is_signed_v<U>, std::make_signed_t<std::common_type_t<T, U>>, std::common_type_t<T, U>>;

// 商を負・正の方向に丸める。除数は非零で、引数と商は共通整数型で表現可能とする。時間・空間 O(1)。
template <class T, class U>
constexpr auto div_ceil(T a, U b) {
    using C = common_int_t<T, U>;
    C ca = static_cast<C>(a);
    C cb = static_cast<C>(b);
    C q = ca / cb;
    C r = ca % cb;
    if (r != 0 && ((ca < 0) == (cb < 0))) {
        ++q;
    }
    return q;
}

template <class T, class U>
constexpr auto div_floor(T a, U b) {
    using C = common_int_t<T, U>;
    C ca = static_cast<C>(a);
    C cb = static_cast<C>(b);
    C q = ca / cb;
    C r = ca % cb;
    if (r != 0 && ((ca < 0) != (cb < 0))) {
        --q;
    }
    return q;
}

// 非負の剰余を返す。法は非零で、引数は共通整数型で表現可能とする。時間・空間 O(1)。
template <class T, class U>
constexpr auto mod(T a, U m) {
    using C = common_int_t<T, U>;
    C ca = static_cast<C>(a);
    C cm = static_cast<C>(m);
    if constexpr (std::is_signed_v<C>) {
        if (cm == -1) return C(0);
    }
    C r = ca % cm;
    if (r < 0) {
        if (cm < 0) return C(r - cm);
        r += cm;
    }
    return r;
}

// 整数・数え上げ

// n 個の相異なる要素から順序を区別せず 2 個を選ぶ組数 nC2。
// 0 <= n <= 2^32 (LP64 の long に結果が収まる範囲)。n = 0, 1 なら 0。
// 時間 O(1)、追加空間 O(1)。
constexpr long choose2(long n) {
    assert(0 <= n && n <= (1L << 32));
    // n <= 2^32 なら 2 で割る前の積も unsigned long に収まる。
    // n = 0 の場合も符号なし整数演算なので 0 になる。
    auto m = static_cast<unsigned long>(n);
    return long(m * (m - 1) / 2);
}

// 非負整数 a, b の最小公倍数が limit 以下ならその値、超えるなら -1 を返す。
// 0 <= a, b, limit <= LONG_MAX。a または b が 0 なら 0。
// 掛け算の前に上限を調べるのでオーバーフローしない。時間 O(log(min(a, b)+2))、追加空間 O(1)。
inline long lcm_at_most(long a, long b, long limit) {
    assert(0 <= a && 0 <= b && 0 <= limit);
    if (a == 0 || b == 0) return 0;
    a /= std::gcd(a, b);
    if (a > limit / b) return -1;
    return a * b;
}

// x^k <= n を満たす最大の非負整数 x を返す。k >= 1。既定値は平方根の切り捨て。
// 乗算前に除算で上限を確認し、64 bit 全域で桁あふれを避ける。時間 O(log(n+2))、空間 O(1)。
inline std::uint64_t kth_root_integer(std::uint64_t n, int k = 2) {
    assert(k >= 1);
    if (k == 1 || n <= 1) return n;
    if (k >= 64) return 1;
    auto fits = [n, k](std::uint64_t x) {
        std::uint64_t value = 1;
        for (int i = 0; i < k; ++i) {
            if (value > n / x) return false;
            value *= x;
        }
        return true;
    };
    std::uint64_t lo = 1, hi = std::uint64_t{1} << ((std::bit_width(n) + k - 1) / k);
    while (hi - lo > 1) {
        auto mid = lo + (hi - lo) / 2;
        if (fits(mid))
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

// floor(n/i) が一定となる極大区間 [l, r) を昇順に列挙し、f(l, r, 商) を呼ぶ。
// 0 <= n < LONG_MAX、対象は 1 <= i <= n。n = 0 なら呼び出さない。
// f が O(1) のとき時間 O(√n)、追加空間 O(1)。
template <class F>
void for_each_quotient(long n, F f) {
    assert(0 <= n && n < std::numeric_limits<long>::max());
    for (long l = 1; l <= n;) {
        long q = n / l;
        long r = n / q + 1;
        f(l, r, q);
        l = r;
    }
}

// {r^n, Σ_{0 <= i < n} r^i} を返す。n >= 0、n = 0 なら {1, 0}。
// T は 0, 1 と途中の加算・乗算を表せること。除算せず、合成数を法とする ModInt でも使える。
// 加算・乗算の回数は O(log(n+1))、追加空間 O(1)。
template <class T>
constexpr std::pair<T, T> geometric_power_sum(T r, long n) {
    assert(n >= 0);
    T power(1), sum(0);
    for (int i = int(std::bit_width(static_cast<unsigned long>(n))) - 1; i >= 0; --i) {
        // 読み終えた上位ビットが k なら、まず k 項を 2 組つなぎ、次のビットが 1 なら 1 項足す。
        sum = sum + power * sum;
        power = power * power;
        if ((n >> i) & 1) {
            sum = sum + power;
            power = power * r;
        }
    }
    return {power, sum};
}

template <class T>
inline constexpr T INF = std::numeric_limits<T>::max() / 2;

template <>
inline constexpr float INF<float> = std::numeric_limits<float>::infinity();

template <>
inline constexpr double INF<double> = std::numeric_limits<double>::infinity();

template <>
inline constexpr long double INF<long double> = std::numeric_limits<long double>::infinity();

// 各次元の長さと初期値から多次元 vector を作る。各次元で確保する要素数の合計に比例する時間・空間を使う。
template <class T>
auto make_vector(std::size_t size, T&& initial_value) {
    return std::vector<std::decay_t<T>>(size, std::forward<T>(initial_value));
}

template <class... Args>
auto make_vector(std::size_t size, Args&&... args) {
    auto inner = make_vector(std::forward<Args>(args)...);
    return std::vector<decltype(inner)>(size, inner);
}

// start からの連番を n 個返す。n >= 0。時間・空間 O(n)。
template <class T = int>
std::vector<T> iota_vec(int n, T start = 0) {
    std::vector<T> v(n);
    std::iota(v.begin(), v.end(), start);
    return v;
}

// v を 2 回連結した配列を返す。時間・空間 O(n)。
template <class T>
std::vector<T> doubled_vec(const std::vector<T>& v) {
    std::vector<T> res;
    res.reserve(v.size() * 2);
    res.insert(res.end(), v.begin(), v.end());
    res.insert(res.end(), v.begin(), v.end());
    return res;
}

// 配列・順列

// p[i] = value(0) + ... + value(i-1) となる長さ n+1 の累積和配列を返す。p[0] は T(0)。
// 0 <= n < INT_MAX。value(i) は i の昇順に各 1 回呼ぶ。n=0 では {T(0)} のみ。
// 各値を T に変換してから足す。変換と途中の和が T の表現範囲に収まること。
// value と加算・変換が O(1) なら時間 O(n+1)、結果を除く追加空間 O(1)。
template <class T = long, class F>
std::vector<T> prefix_sums(int n, F value) {
    assert(0 <= n && n < std::numeric_limits<int>::max());
    std::vector<T> p;
    p.reserve(n + 1);
    p.push_back(T(0));
    for (int i = 0; i < n; ++i) p.push_back(p.back() + T(value(i)));
    return p;
}

// 入力配列 a の累積和。a の長さは INT_MAX 未満。既定では long に変換してから足す。
template <class T = long, class U>
std::vector<T> prefix_sums(const std::vector<U>& a) {
    assert(a.size() < static_cast<std::size_t>(std::numeric_limits<int>::max()));
    return prefix_sums<T>(int(a.size()), [&](int i) { return T(a[i]); });
}

// 座標圧縮し、入力順の順位 rank（0 始まり）と、重複を除いた昇順の値 values を返す。
// values[rank[i]] は a[i] と < で同値。空列なら両方とも空。
// n = a.size() は int に収まり、T はコピー可能で < は狭義弱順序とする。
// 比較・コピーが O(1) のとき時間 O(n log(n+1))、追加空間 O(n)。
template <class T>
std::pair<std::vector<int>, std::vector<T>> coordinate_compress(const std::vector<T>& a) {
    int n = int(a.size());
    std::vector<int> order(n), rank(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });

    std::vector<T> values;
    values.reserve(n);
    for (int i : order) {
        if (values.empty() || values.back() < a[i]) values.push_back(a[i]);
        rank[i] = int(values.size()) - 1;
    }
    return {std::move(rank), std::move(values)};
}

// 0 始まりの順列 p の逆順列を返す。inv[p[i]] == i。空なら空。
// p は [0, n) の全単射、n は int に収まること。時間 O(n)、結果を除く追加空間 O(1)。
inline std::vector<int> inverse_permutation(const std::vector<int>& p) {
    assert(p.size() <= static_cast<std::size_t>(std::numeric_limits<int>::max()));
    int n = int(p.size());
    std::vector<int> inv(n, -1);
    for (int i = 0; i < n; ++i) {
        assert(0 <= p[i] && p[i] < n);
        assert(inv[p[i]] == -1);
        inv[p[i]] = i;
    }
    return inv;
}

// 各 i について、j < i かつ a[i] < a[j] を満たす最大の j を返す（0 始まり、なければ -1）。
// 空列には空列を返す。n = a.size() は int に収まり、< は狭義弱順序とする。
// 比較が O(1) のとき時間 O(n)、戻り値を除く追加空間 O(1)。
template <class T>
std::vector<int> previous_greater_indices(const std::vector<T>& a) {
    int n = int(a.size());
    std::vector<int> prev(n);
    for (int i = 0; i < n; ++i) {
        // prev[j] は単調スタックで j の下にある添字。a[i] 以下の要素は今後も i より遠いので外す。
        int j = i - 1;
        while (j != -1 && !(a[i] < a[j])) j = prev[j];
        prev[i] = j;
    }
    return prev;
}

// 文字列が回文かを判定する。空文字列も真。時間 O(n)、追加空間 O(1)。
inline bool is_palindrome(std::string_view s) {
    return std::equal(s.begin(), s.begin() + s.size() / 2, s.rbegin());
}

// from_base 進の整数文字列を to_base 進に変換する。基数は 2～36、値は long の範囲。
// 入力は数字と英字（大小可）、先頭の '-' に対応。空白・基数接頭辞は読み飛ばさない。
// 成功時は {true, 小文字の表記}、不正入力・範囲外は {false, ""}。時間 O(入出力桁数)、追加空間 O(1)。
inline std::pair<bool, std::string> convert_base(std::string_view s, int from_base, int to_base) {
    if (s.empty() || from_base < 2 || from_base > 36 || to_base < 2 || to_base > 36) return {false, {}};
    long value;
    const char* end = s.data() + s.size();
    auto [pos, error] = std::from_chars(s.data(), end, value, from_base);
    if (error != std::errc{} || pos != end) return {false, {}};

    // 2 進での絶対値の最大桁数と負号が収まる。
    char buffer[std::numeric_limits<unsigned long>::digits + 1];
    auto result = std::to_chars(buffer, buffer + sizeof(buffer), value, to_base);
    return {true, std::string(buffer, result.ptr)};
}

// |n| の base 進表記の各桁の和。base >= 2。時間 O(桁数)、追加空間 O(1)。
constexpr int digit_sum(long n, int base = 10) {
    assert(base >= 2);
    unsigned long u = (n < 0) ? -static_cast<unsigned long>(n) : static_cast<unsigned long>(n);
    int sum = 0;
    while (u > 0) {
        sum += static_cast<int>(u % base);
        u /= base;
    }
    return sum;
}

// 文字列中の十進数字の和。結果が int に収まること。時間 O(n)、追加空間 O(1)。
constexpr int digit_sum(std::string_view s) {
    int sum = 0;
    for (char c : s) {
        if ('0' <= c && c <= '9') {
            sum += c - '0';
        }
    }
    return sum;
}

// 連続する同値の要素を (値, 個数) にまとめる。時間 O(n)、結果の空間 O(区間数)。
template <class R>
auto run_length_encoding(const R& r) {
    using T = std::ranges::range_value_t<R>;
    std::vector<std::pair<T, int>> res;

    for (const auto& x : r) {
        if (res.empty() || res.back().first != x) {
            res.emplace_back(x, 1);
        } else {
            res.back().second++;
        }
    }
    return res;
}

// 連長圧縮された 2 列を展開せず、どちらかの区間が終わるたびに左から f(値 a, 値 b, 長さ) を呼ぶ。
// 入力は (値, 長さ) の列。各長さは long に収まる正整数で、展開後の長さは等しいこと。両方空なら何もしない。
// f が O(1) なら、圧縮後の区間数を n, m として時間 O(n + m)、追加空間 O(1)。
template <class A, class B, class F>
void run_length_zip(const A& a, const B& b, F f) {
    auto i = a.begin();
    auto j = b.begin();
    long left_a = 0, left_b = 0;
    while (i != a.end() && j != b.end()) {
        if (left_a == 0) left_a = i->second;
        if (left_b == 0) left_b = j->second;
        const long len = std::min(left_a, left_b);
        assert(len > 0);
        f(i->first, j->first, len);
        left_a -= len;
        left_b -= len;
        if (left_a == 0) ++i;
        if (left_b == 0) ++j;
    }
    assert(i == a.end() && j == b.end());
}
