#pragma once
#include <cassert>
#include <limits>
#include <vector>

#include "../../data_structure/monoid.hpp"

namespace internal {

// 素数 p ごとに i と ip の間で値を伝播し、同時に合成数をふるい落とす。
template <class F>
void for_each_divisor_transform_pair(int n, bool multiples, bool inverse, F f) {
    std::vector<char> composite(n);
    for (int k = 1; k < n; ++k) {
        if (composite[k]) continue;
        int p = k + 1, m = n / p;
        // 約数和は小さい順、倍数和は大きい順。逆変換はそれぞれ逆順に引く。
        for (int t = 1; t <= m; ++t) {
            int i = multiples != inverse ? m + 1 - t : t;
            int j = i * p;
            if (i > 1) composite[j - 1] = 1;
            int to = multiples ? i : j, from = multiples ? j : i;
            f(to - 1, from - 1);
        }
    }
}

template <class T>
void divisor_transform(std::vector<T>& a, bool multiples, bool inverse) {
    assert(a.size() <= std::numeric_limits<int>::max());
    for_each_divisor_transform_pair(int(a.size()), multiples, inverse, [&](int to, int from) {
        if (inverse) a[to] -= a[from];
        else a[to] += a[from];
    });
}

}  // namespace internal

// 正整数 i (1 <= i <= n) の値を a[i-1] に置く。各 i の約数について総和を求める。
// inverse が真ならメビウス変換で元に戻す。空配列も可。長さ n は int、途中の値も T に収まること。
// 以下の 4 関数は時間 O(n log log(n+3))、追加空間 O(n)。
template <class T>
void divisor_zeta_transform(std::vector<T>& a, bool inverse = false) {
    internal::divisor_transform(a, false, inverse);
}

// 各 i の倍数（n 以下）について総和を求める。inverse が真なら逆変換。
template <class T>
void multiple_zeta_transform(std::vector<T>& a, bool inverse = false) {
    internal::divisor_transform(a, true, inverse);
}

// 正整数 i の値を a[i-1] に置き、各 i の全約数（自身を含む）の値を可換モノイド M で集計する。
// M::commutative = true を明示すること。逆元・冪等性は不要。空配列も可、長さ n は int。
// 演算・コピーが O(1) なら時間 O(n log log(n+3))、追加空間 O(n)。
template <class M>
    requires M::commutative
void divisor_fold(std::vector<typename M::S>& a) {
    assert(a.size() <= std::numeric_limits<int>::max());
    internal::for_each_divisor_transform_pair(int(a.size()), false, false, [&](int to, int from) {
        a[to] = M::op(a[to], a[from]);
    });
}

// 各 i の全倍数（自身を含む、n 以下）の値を可換モノイド M で集計する。条件・計算量は divisor_fold と同じ。
template <class M>
    requires M::commutative
void multiple_fold(std::vector<typename M::S>& a) {
    assert(a.size() <= std::numeric_limits<int>::max());
    internal::for_each_divisor_transform_pair(int(a.size()), true, false, [&](int to, int from) {
        a[to] = M::op(a[to], a[from]);
    });
}

// gcd(i, j) = k となる a[i-1] * b[j-1] の総和を c[k-1] に返す。入力の長さは等しいこと。
template <class T>
std::vector<T> gcd_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    assert(a.size() == b.size());
    auto x = a, y = b;
    multiple_zeta_transform(x);
    multiple_zeta_transform(y);
    for (int i = 0; i < int(x.size()); ++i) x[i] *= y[i];
    multiple_zeta_transform(x, true);
    return x;
}

// 同様に lcm(i, j) = k で集計する。最小公倍数が n を超える組は含めない。
template <class T>
std::vector<T> lcm_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    assert(a.size() == b.size());
    auto x = a, y = b;
    divisor_zeta_transform(x);
    divisor_zeta_transform(y);
    for (int i = 0; i < int(x.size()); ++i) x[i] *= y[i];
    divisor_zeta_transform(x, true);
    return x;
}
