#include "data_structure/wavelet_matrix.hpp"

#include <cassert>
#include <climits>
#include <cstdint>
#include <limits>
#include <random>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

template <class WM, class T>
constexpr bool has_count_sum_less = requires(const WM& wm, const T& x) { wm.count_sum_less(0, 0, x); };
template <class WM, class T>
constexpr bool has_count_sum_less_eq = requires(const WM& wm, const T& x) { wm.count_sum_less_eq(0, 0, x); };
template <class WM, class T>
constexpr bool has_sum_less_eq = requires(const WM& wm, const T& x) { wm.sum_less_eq(0, 0, x); };

static_assert(has_count_sum_less<WaveletMatrix<int>, int>);
static_assert(has_count_sum_less_eq<WaveletMatrix<int>, int>);
static_assert(has_sum_less_eq<WaveletMatrix<int>, int>);
static_assert(!has_count_sum_less<WaveletMatrix<int, void>, int>);
static_assert(!has_count_sum_less_eq<WaveletMatrix<int, void>, int>);
static_assert(!has_sum_less_eq<WaveletMatrix<int, void>, int>);
static_assert(std::is_same_v<decltype(std::declval<const WaveletMatrix<int>&>().count_sum_less(0, 0, 0)), std::pair<int, long>>);
static_assert(std::is_same_v<decltype(std::declval<const WaveletMatrix<int>&>().count_sum_less_eq(0, 0, 0)), std::pair<int, long>>);

template <class T, class SumT>
void check_query(const WaveletMatrix<T, SumT>& wm, const std::vector<T>& a, const std::vector<SumT>& w, int l, int r, const T& x) {
    int cl = 0, cle = 0;
    SumT sl{}, sle{};
    for (int i = l; i < r; ++i) {
        if (a[i] < x) {
            ++cl;
            sl += w[i];
        }
        if (!(x < a[i])) {
            ++cle;
            sle += w[i];
        }
    }
    assert((wm.count_sum_less(l, r, x) == std::pair<int, SumT>{cl, sl}));
    assert((wm.count_sum_less_eq(l, r, x) == std::pair<int, SumT>{cle, sle}));
    assert(wm.sum_less_eq(l, r, x) == sle);
    // 既存の単独クエリも独立計算と一致する。
    assert(wm.count_less(l, r, x) == cl);
    assert(wm.sum_less(l, r, x) == sl);
    assert(wm.count_less_eq(l, r, x) == cle);
}

template <class T, class SumT>
void check(const std::vector<T>& a, const std::vector<SumT>& w, const std::vector<T>& xs) {
    const WaveletMatrix<T, SumT> wm(a, w);
    int n = int(a.size());
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r)
            for (const T& x : xs) check_query(wm, a, w, l, r, x);
}

int main() {
    const WaveletMatrix<int> empty;
    assert((empty.count_sum_less(0, 0, INT_MAX) == std::pair<int, long>{0, 0}));
    assert((empty.count_sum_less_eq(0, 0, INT_MIN) == std::pair<int, long>{0, 0}));
    assert(empty.sum_less_eq(0, 0, INT_MAX) == 0);
    WaveletMatrix<int, void> plain({-3, 4, 4, 0});
    assert(plain.count_less_eq(0, 4, 4) == 4 && plain.count_less(0, 4, 4) == 2);
    std::vector<int> a{0, 4, 4, -3, 1};
    const WaveletMatrix<int> values(a);
    std::vector<long> w(a.begin(), a.end());
    for (int l = 0; l <= int(a.size()); ++l)
        for (int r = l; r <= int(a.size()); ++r)
            for (int x : {INT_MIN, -3, -2, 4, INT_MAX}) check_query(values, a, w, l, r, x);

    check<int, long>({}, {}, {INT_MIN, 0, INT_MAX});
    check<int, long>({INT_MIN}, {7}, {INT_MIN, INT_MIN + 1, INT_MAX});
    check<int, long>({INT_MAX, INT_MIN, INT_MAX, 0, INT_MIN}, {1, -2, 6, -12, 5},
                     {INT_MIN, INT_MIN + 1, -1, 0, 1, INT_MAX - 1, INT_MAX});
    check<long, long>({LONG_MAX, LONG_MIN, LONG_MAX, -9}, {1, -1, 4, -5},
                       {LONG_MIN, LONG_MIN + 1, -9, 0, LONG_MAX - 1, LONG_MAX});
    check<unsigned long long, long>({ULLONG_MAX, 0, 1, ULLONG_MAX}, {-1, 0, 6, 3}, {0, 1, 2, ULLONG_MAX - 1, ULLONG_MAX});
    check<std::string, long>({"b", "", "ab", "a", "b"}, {5, 6, -8, 2, -6}, {"", "a", "aa", "ab", "b", "c"});
    check<std::pair<int, int>, long>({{1, 2}, {-1, 2}, {1, 3}, {1, 2}}, {4, -1, 3, -2},
                                     {{-2, 5}, {-1, 2}, {1, 1}, {1, 2}, {1, 3}, {2, 0}});
    // 浮動小数点キーでは x + 1 による読み替えはできない。
    long double inf = std::numeric_limits<long double>::infinity();
    check<long double, long>({0.5L, -inf, 0.5L, 0.25L, inf}, {4, 1, -7, 10, 2},
                             {-inf, -0.5L, 0.25L, 0.375L, 0.5L, 0.75L, inf});
    check<int, long double>({2, 1, 2, 3}, {0.5L, -1.25L, 2.125L, 0.5L}, {0, 1, 2, 3, 4});
    check<int, __int128_t>({2, -1, 1, 2}, {LONG_MAX, LONG_MIN, LONG_MAX, LONG_MAX}, {-2, -1, 1, 2, 3});

    // 小さな全列と全区間。値と重みを独立に扱う。
    for (int n = 0, kinds = 1; n <= 5; ++n, kinds *= 3) {
        for (int code = 0; code < kinds; ++code) {
            std::vector<int> a(n);
            std::vector<long> w(n);
            int v = code;
            for (int i = 0; i < n; ++i) {
                a[i] = v % 3 - 1;
                v /= 3;
                w[i] = (i * 5 + code) % 11 - 5;
            }
            check(a, w, {-2, -1, 0, 1, 2});
        }
    }
    std::mt19937 rng(339438);
    for (int t = 0; t < 500; ++t) {
        int n = int(rng() % 30);
        std::vector<int> a(n);
        std::vector<long> w(n);
        for (int i = 0; i < n; ++i) {
            a[i] = int(rng() % (1 + t % 41)) - 15;
            w[i] = int(rng() % 2001) - 1000;
        }
        check(a, w, {-20, -15, -1, 0, 3, 10, 30});
    }
    // ビットベクトルの 64-bit ブロック境界と複数レベルをまたぐ。
    for (int n : {63, 64, 65, 127, 128, 129}) {
        std::vector<int> a(n);
        std::vector<long> w(n);
        for (int i = 0; i < n; ++i) {
            a[i] = i * 17 % 19 - 9;
            w[i] = i % 7 - 3;
        }
        const WaveletMatrix<int> wm(a, w);
        for (int q = 0; q < 1000; ++q) {
            int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
            if (l > r) std::swap(l, r);
            check_query(wm, a, w, l, r, int(rng() % 23) - 11);
        }
    }

    constexpr int n = 200000;
    const WaveletMatrix<int> large(std::vector<int>(n, 1000000000));
    assert((large.count_sum_less_eq(0, n, 1000000000) == std::pair<int, long>{n, long(n) * 1000000000}));
    assert((large.count_sum_less(0, n, 1000000000) == std::pair<int, long>{0, 0}));
    assert(large.sum_less_eq(n, n, INT_MAX) == 0);
}
