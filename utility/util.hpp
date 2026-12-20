#pragma once
#include <algorithm>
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
