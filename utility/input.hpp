#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <cerrno>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#endif

namespace internal {

struct FastIO {
    FastIO() {
        std::ios_base::sync_with_stdio(false);
        std::cin.tie(nullptr);
    }
};
inline FastIO fast_io_init;

inline bool stdin_is_terminal() {
#if defined(__unix__) || defined(__APPLE__)
    return isatty(fileno(stdin));
#else
    return false;
#endif
}

template <class T>
constexpr bool is_char_v = std::is_same_v<T, char> || std::is_same_v<T, signed char> || std::is_same_v<T, unsigned char>;

template <class T>
constexpr bool is_signed_int_v = (std::is_integral_v<T> && std::is_signed_v<T> && !is_char_v<T>) || std::is_same_v<T, __int128_t>;

template <class T>
constexpr bool is_unsigned_int_v =
    (std::is_integral_v<T> && std::is_unsigned_v<T> && !is_char_v<T> && !std::is_same_v<T, bool>) || std::is_same_v<T, __uint128_t>;

class Scanner {
    static constexpr long buf_size_ = 1 << 17;
    char buf_[buf_size_];
    char* ptr_ = buf_;
    char* end_ = buf_;
    std::string tmp_;
#ifdef LOCAL
    long read_count_ = 0;
    bool used_ = false;
    bool failed_ = false;
#endif

    [[gnu::noinline]] bool fill() {
#if defined(__unix__) || defined(__APPLE__)
        ssize_t n;
        do {
            n = ::read(STDIN_FILENO, buf_, buf_size_);
        } while (n < 0 && errno == EINTR);
        if (n <= 0) {
            ptr_ = end_ = buf_;
            return false;
        }
#else
        std::size_t n = std::fread(buf_, 1, buf_size_, stdin);
        if (n == 0) {
            ptr_ = end_ = buf_;
            return false;
        }
#endif
        ptr_ = buf_;
        end_ = buf_ + n;
        return true;
    }

    bool skip_ws(char*& p, char*& e) {
        while (true) {
            while (p < e && static_cast<unsigned char>(*p) <= ' ')
                ++p;
            if (p < e) return true;
            ptr_ = p;
            if (!fill()) {
                p = ptr_;
                e = end_;
                return false;
            }
            p = ptr_;
            e = end_;
        }
    }

#ifdef LOCAL
    [[noreturn]] void fail_read() {
        failed_ = true;
        std::cerr << "[input error] 入力が足りないか、型が合いません。\n"
                  << "  " << read_count_ << " 個目の値を読み込めませんでした。\n"
                  << "  N と M、H と W、辺数 m、配列長 n などを間違えていないか確認してください。\n";
        std::abort();
    }
#endif

   public:
    ~Scanner() {
#ifdef LOCAL
        if (!used_ || stdin_is_terminal() || failed_) return;
        char* p = ptr_;
        char* e = end_;
        if (skip_ws(p, e)) {
            std::string extra;
            while (true) {
                char* start = p;
                while (p < e && static_cast<unsigned char>(*p) > ' ')
                    ++p;
                extra.append(start, p);
                ptr_ = p;
                if (p < e || !fill()) break;
                p = ptr_;
                e = end_;
            }
            if (!extra.empty()) {
                std::cerr << "[input error] 入力が余っています。\n"
                          << "  最初に余った値: " << extra << '\n'
                          << "  N と M、H と W、辺数 m、配列長 n などを間違えていないか確認してください。\n";
                std::abort();
            }
        }
#endif
    }

    void read_char(char& out) {
        char* p = ptr_;
        char* e = end_;
        if (!skip_ws(p, e)) {
#ifdef LOCAL
            used_ = true;
            ++read_count_;
            fail_read();
#else
            return;
#endif
        }
#ifdef LOCAL
        used_ = true;
        ++read_count_;
#endif
        out = *p++;
        ptr_ = p;
    }

    void read_token(std::string& s) {
        char* p = ptr_;
        char* e = end_;
        if (!skip_ws(p, e)) {
#ifdef LOCAL
            used_ = true;
            ++read_count_;
            fail_read();
#else
            s.clear();
            return;
#endif
        }
#ifdef LOCAL
        used_ = true;
        ++read_count_;
#endif
        char* start = p;
        while (p < e && static_cast<unsigned char>(*p) > ' ')
            ++p;
        if (p < e) {
            s.assign(start, p);
            ptr_ = p;
            return;
        }
        s.assign(start, p);
        ptr_ = p;
        while (fill()) {
            p = ptr_;
            e = end_;
            start = p;
            while (p < e && static_cast<unsigned char>(*p) > ' ')
                ++p;
            s.append(start, p);
            ptr_ = p;
            if (p < e) break;
        }
    }

    template <class T>
    void read_int(T& out) {
        char* p = ptr_;
        char* e = end_;
        if (!skip_ws(p, e)) {
#ifdef LOCAL
            used_ = true;
            ++read_count_;
            fail_read();
#else
            return;
#endif
        }
#ifdef LOCAL
        used_ = true;
        ++read_count_;
#endif
        bool neg = false;
        if (*p == '-' || *p == '+') {
            neg = (*p == '-');
            ++p;
            if (p == e) {
                ptr_ = p;
                if (!fill()) {
#ifdef LOCAL
                    fail_read();
#else
                    return;
#endif
                }
                p = ptr_;
                e = end_;
            }
        }

        using U = std::conditional_t<(sizeof(T) > 8), __uint128_t, unsigned long>;
        U val = 0;

#ifdef LOCAL
        if constexpr (is_unsigned_int_v<T>) {
            if (neg) fail_read();
        }
        constexpr int bits = static_cast<int>(sizeof(T) * 8);
        U limit = 0;
        if constexpr (is_signed_int_v<T>) {
            U max_neg = U(1) << (bits - 1);
            limit = neg ? max_neg : (max_neg - 1);
        } else if constexpr (std::is_same_v<T, bool>) {
            limit = 1;
        } else {
            limit = (bits == static_cast<int>(sizeof(U) * 8)) ? ~U(0) : ((U(1) << bits) - 1);
        }
        U limit_div10 = limit / 10;
        U limit_mod10 = limit % 10;

        long digits = 0;
        while (true) {
            while (p < e && static_cast<unsigned char>(*p) > ' ') {
                unsigned char c = static_cast<unsigned char>(*p++);
                if (c < '0' || c > '9') fail_read();
                U d = static_cast<U>(c - '0');
                if (val > limit_div10 || (val == limit_div10 && d > limit_mod10)) fail_read();
                val = val * 10 + d;
                ++digits;
            }
            if (p < e) break;
            ptr_ = p;
            if (!fill()) {
                p = ptr_;
                break;
            }
            p = ptr_;
            e = end_;
        }
        ptr_ = p;
        if (digits == 0) fail_read();
#else
        if constexpr (std::endian::native == std::endian::little) {
            while (e - p >= 8) {
                std::uint64_t chunk;
                std::memcpy(&chunk, p, 8);
                if ((((chunk ^ 0x3030303030303030ULL) | ((chunk + 0x0606060606060606ULL) ^ 0x3030303030303030ULL)) &
                     0xF0F0F0F0F0F0F0F0ULL) != 0) {
                    break;
                }
                chunk -= 0x3030303030303030ULL;
                std::uint64_t y = (chunk & 0x00FF00FF00FF00FFULL) * 10 + ((chunk >> 8) & 0x00FF00FF00FF00FFULL);
                std::uint64_t z = (y & 0x0000FFFF0000FFFFULL) * 100 + ((y >> 16) & 0x0000FFFF0000FFFFULL);
                std::uint64_t v8 = (z & 0x00000000FFFFFFFFULL) * 10000 + (z >> 32);
                val = val * 100000000ULL + static_cast<U>(v8);
                p += 8;
            }
        }
        while (true) {
            while (p < e && static_cast<unsigned char>(*p) > ' ') {
                val = val * 10 + static_cast<unsigned char>(*p++) - '0';
            }
            if (p < e) break;
            ptr_ = p;
            if (!fill()) {
                p = ptr_;
                break;
            }
            p = ptr_;
            e = end_;
        }
        ptr_ = p;
#endif
        if constexpr (std::is_same_v<T, bool>) {
            out = (val != 0);
        } else {
            out = neg ? static_cast<T>(U(0) - val) : static_cast<T>(val);
        }
    }

    template <class T>
    void read_float(T& out) {
        char* p = ptr_;
        char* e = end_;
        if (!skip_ws(p, e)) {
#ifdef LOCAL
            used_ = true;
            ++read_count_;
            fail_read();
#else
            return;
#endif
        }
#ifdef LOCAL
        used_ = true;
        ++read_count_;
#endif
        char* start = p;
        bool neg = false;
        if (*p == '-' || *p == '+') {
            neg = (*p == '-');
            ++p;
        }
        unsigned long m = 0;
        int digits = 0;
        int frac = 0;
        bool seen_dot = false;
        bool fast_ok = true;
        while (p < e && static_cast<unsigned char>(*p) > ' ') {
            unsigned char c = static_cast<unsigned char>(*p);
            if (c >= '0' && c <= '9') {
                m = m * 10 + (c - '0');
                ++digits;
                if (seen_dot) ++frac;
            } else if (c == '.' && !seen_dot) {
                seen_dot = true;
            } else {
                fast_ok = false;
                break;
            }
            ++p;
        }
        constexpr int max_digits = (sizeof(T) > 8) ? 18 : 15;
        if (fast_ok && p < e && digits > 0 && digits <= max_digits && frac <= 18) {
            static constexpr long double pow10_tbl[19] = {
                1e0L, 1e1L, 1e2L, 1e3L, 1e4L, 1e5L, 1e6L, 1e7L, 1e8L, 1e9L, 1e10L, 1e11L, 1e12L, 1e13L, 1e14L, 1e15L, 1e16L, 1e17L, 1e18L,
            };
            T res = static_cast<T>(m);
            if (frac > 0) res /= static_cast<T>(pow10_tbl[frac]);
            out = neg ? -res : res;
            ptr_ = p;
            return;
        }
        while (p < e && static_cast<unsigned char>(*p) > ' ')
            ++p;
        if (p < e) {
            auto [res_p, ec] = std::from_chars(start, p, out);
#ifdef LOCAL
            if (ec != std::errc{} || res_p != p) fail_read();
#else
            (void)res_p;
            (void)ec;
#endif
            ptr_ = p;
            return;
        }
        tmp_.assign(start, p);
        ptr_ = p;
        while (fill()) {
            p = ptr_;
            e = end_;
            start = p;
            while (p < e && static_cast<unsigned char>(*p) > ' ')
                ++p;
            tmp_.append(start, p);
            ptr_ = p;
            if (p < e) break;
        }
        auto [res_p, ec] = std::from_chars(tmp_.data(), tmp_.data() + tmp_.size(), out);
#ifdef LOCAL
        if (ec != std::errc{} || res_p != tmp_.data() + tmp_.size()) fail_read();
#else
        (void)res_p;
        (void)ec;
#endif
    }
};

inline Scanner g_scanner;

template <class T>
void read_value(T& x);
template <class T1, class T2>
void read_value(std::pair<T1, T2>& p);
template <class... Args>
void read_value(std::tuple<Args...>& t);
template <class T>
void read_value(std::vector<T>& v);

template <class T>
void read_value(T& x) {
    if constexpr (std::is_same_v<T, std::string>) {
        g_scanner.read_token(x);
    } else if constexpr (std::is_same_v<T, char>) {
        g_scanner.read_char(x);
    } else if constexpr (std::is_floating_point_v<T>) {
        g_scanner.read_float(x);
    } else {
        g_scanner.read_int(x);
    }
}

template <class T1, class T2>
void read_value(std::pair<T1, T2>& p) {
    read_value(p.first);
    read_value(p.second);
}

template <class... Args>
void read_value(std::tuple<Args...>& t) {
    std::apply([](auto&... args) { (read_value(args), ...); }, t);
}

template <class T>
void read_value(std::vector<T>& v) {
    for (auto& elem : v)
        read_value(elem);
}

template <class T>
void adjust_zero_indexed(T& val);
template <class T1, class T2>
void adjust_zero_indexed(std::pair<T1, T2>& p);
template <class... Args>
void adjust_zero_indexed(std::tuple<Args...>& t);
template <class T>
void adjust_zero_indexed(std::vector<T>& v);

template <class T>
void adjust_zero_indexed(T& val) {
    if constexpr (is_signed_int_v<T> || is_unsigned_int_v<T>) {
        --val;
    }
}

template <class T1, class T2>
void adjust_zero_indexed(std::pair<T1, T2>& p) {
    adjust_zero_indexed(p.first);
    adjust_zero_indexed(p.second);
}

template <class... Args>
void adjust_zero_indexed(std::tuple<Args...>& t) {
    std::apply([](auto&... args) { (adjust_zero_indexed(args), ...); }, t);
}

template <class T>
void adjust_zero_indexed(std::vector<T>& v) {
    for (auto& elem : v)
        adjust_zero_indexed(elem);
}

}  // namespace internal

// 複数変数の読み込み
// 計算量: O(入力文字数)
template <class... Args>
void read(Args&... args) {
    (internal::read_value(args), ...);
}

// 単一値の読み込み
// 計算量: O(入力文字数)
template <class T = long>
T read_val() {
    T val;
    internal::read_value(val);
    return val;
}

// 1-indexed 入力を 0-indexed に変換して読み込み
// 計算量: O(入力文字数)
template <class T = long>
T read_zero_idx() {
    T val;
    internal::read_value(val);
    internal::adjust_zero_indexed(val);
    return val;
}

// pair の読み込み
// 計算量: O(入力文字数)
template <class T1 = long, class T2 = long>
std::pair<T1, T2> read_pair() {
    std::pair<T1, T2> p;
    internal::read_value(p);
    return p;
}

// tuple の読み込み
// 計算量: O(入力文字数)
template <class... Args>
std::tuple<Args...> read_tuple() {
    std::tuple<Args...> t;
    internal::read_value(t);
    return t;
}

// 長さ n の配列の読み込み (事前条件: n >= 0)
// 計算量: 時間 O(n + 入力文字数), 空間 O(n)
template <class T = long>
std::vector<T> read_vec(long n, bool zero_indexed = false) {
    assert(n >= 0);
    std::vector<T> v(n);
    internal::read_value(v);
    if (zero_indexed) internal::adjust_zero_indexed(v);
    return v;
}

// 長さ n の pair 配列の読み込み (事前条件: n >= 0)
// 計算量: 時間 O(n + 入力文字数), 空間 O(n)
template <class T1 = long, class T2 = long>
std::vector<std::pair<T1, T2>> read_vec_pair(long n, bool zero_indexed = false) {
    return read_vec<std::pair<T1, T2>>(n, zero_indexed);
}

// 長さ n の配列を読み込み、昇順ソートして返す (事前条件: n >= 0)
// 計算量: 時間 O(n log n + 入力文字数), 空間 O(n)
template <class T = long>
std::vector<T> read_sorted_vec(long n, bool zero_indexed = false) {
    auto v = read_vec<T>(n, zero_indexed);
    std::sort(v.begin(), v.end());
    return v;
}

// 長さ n の配列を読み込み、比較関数 comp でソートして返す (事前条件: n >= 0)
// 計算量: 時間 O(n log n + 入力文字数), 空間 O(n)
template <class T = long, class Compare>
    requires(!std::is_same_v<std::decay_t<Compare>, bool>)
std::vector<T> read_sorted_vec(long n, Compare comp, bool zero_indexed = false) {
    auto v = read_vec<T>(n, zero_indexed);
    std::sort(v.begin(), v.end(), comp);
    return v;
}

// 長さ n の配列を (値, 元の添字) の形で読み込む (事前条件: n >= 0)
// 計算量: 時間 O(n + 入力文字数), 空間 O(n)
template <class T = long>
std::vector<std::pair<T, int>> read_indexed_vec(long n, bool zero_indexed = false) {
    assert(n >= 0);
    std::vector<std::pair<T, int>> v(n);
    for (int i = 0; i < n; ++i) {
        internal::read_value(v[i].first);
        if (zero_indexed) internal::adjust_zero_indexed(v[i].first);
        v[i].second = i;
    }
    return v;
}

// 長さ n の配列を (値, 元の添字) で読み込み、値で安定ソートして返す (事前条件: n >= 0)
// 計算量: 時間 O(n log n + 入力文字数), 空間 O(n)
template <class T = long>
std::vector<std::pair<T, int>> read_sorted_indexed_vec(long n, bool zero_indexed = false) {
    auto v = read_indexed_vec<T>(n, zero_indexed);
    std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    return v;
}

// 長さ n の配列を (値, 元の添字) で読み込み、comp で安定ソートして返す (事前条件: n >= 0)
// 計算量: 時間 O(n log n + 入力文字数), 空間 O(n)
template <class T = long, class Compare>
    requires(!std::is_same_v<std::decay_t<Compare>, bool>)
std::vector<std::pair<T, int>> read_sorted_indexed_vec(long n, Compare comp, bool zero_indexed = false) {
    auto v = read_indexed_vec<T>(n, zero_indexed);
    std::stable_sort(v.begin(), v.end(), [&](const auto& a, const auto& b) { return comp(a.first, b.first); });
    return v;
}

// h 行 w 列の 2 次元配列を読み込む (事前条件: h >= 0, w >= 0)
// 計算量: 時間 O(hw + 入力文字数), 空間 O(hw)
template <class T = long>
std::vector<std::vector<T>> read_vec_grid(long h, long w, bool zero_indexed = false) {
    assert(h >= 0 && w >= 0);
    std::vector<std::vector<T>> grid(h, std::vector<T>(w));
    internal::read_value(grid);
    if (zero_indexed) internal::adjust_zero_indexed(grid);
    return grid;
}

// 各行の先頭に長さ m が与えられる可変長 2 次元配列を読み込む (事前条件: n >= 0)
// 計算量: 時間 O(要素数総和 + 入力文字数), 空間 O(要素数総和)
template <class T = long>
std::vector<std::vector<T>> read_vec_var(long n, bool zero_indexed = false) {
    assert(n >= 0);
    std::vector<std::vector<T>> res(n);
    for (long i = 0; i < n; ++i) {
        long m = read_val<long>();
        res[i] = read_vec<T>(m, zero_indexed);
    }
    return res;
}

// 重みなしグラフの隣接リストを読み込む (入力: 1-indexed, 事前条件: n >= 0, m >= 0)
// 計算量: 時間 O(n + m + 入力文字数), 空間 O(n + m)
inline std::vector<std::vector<int>> read_graph(int n, int m, bool directed = false) {
    assert(n >= 0 && m >= 0);
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u = read_zero_idx<int>();
        int v = read_zero_idx<int>();
        assert(0 <= u && u < n && 0 <= v && v < n);
        g[u].push_back(v);
        if (!directed) g[v].push_back(u);
    }
    return g;
}

// 重みありグラフの隣接リスト {to, cost} を読み込む (入力: 1-indexed, 事前条件: n >= 0, m >= 0)
// 計算量: 時間 O(n + m + 入力文字数), 空間 O(n + m)
template <class Cost = long>
std::vector<std::vector<std::pair<int, Cost>>> read_weighted_graph(int n, int m, bool directed = false) {
    assert(n >= 0 && m >= 0);
    std::vector<std::vector<std::pair<int, Cost>>> g(n);
    for (int i = 0; i < m; ++i) {
        int u = read_zero_idx<int>();
        int v = read_zero_idx<int>();
        assert(0 <= u && u < n && 0 <= v && v < n);
        Cost w = read_val<Cost>();
        g[u].emplace_back(v, w);
        if (!directed) g[v].emplace_back(u, w);
    }
    return g;
}
