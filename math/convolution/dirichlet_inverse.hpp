#pragma once
#include <cassert>
#include <iterator>
#include <limits>
#include <vector>
#include "../kth_root_integer.hpp"
#include "dirichlet_convolution.hpp"

// floor(n/k) (1 <= k <= n) の異なる値 x を昇順に並べた各点で、
// F(x) = Σ_{i<=x} f(i) から、ディリクレ積に関する逆元 g の累積和 G(x) を同じ順で返す。
// n >= 0、商の個数は int、途中の値は T に収まり、T(1) / f(1) が逆元になること。
// n = 0 なら入出力は空。時間 O(n^(2/3)+1) と除算 1 回、追加空間 O(√n+1)。
template <class T>
std::vector<T> dirichlet_inverse_prefix_sums(long n, const std::vector<T>& f_sum) {
    assert(n >= 0);
    long root = kth_root_integer(n);
    long count = root + n / (root + 1);
    assert(count <= std::numeric_limits<int>::max() && std::ssize(f_sum) == count);
    if (!n) return {};
    int s = int(root), m = int(count);
    T inv = T(1) / f_sum[0];
    auto f = [&](int i) { return f_sum[i - 1] - f_sum[i - 2]; };

    // i <= s では Σ_{ab=i} f(a)g(b) = [i=1] を倍数に配りながら解く。
    std::vector<T> g_sum(m);
    g_sum[0] = inv;
    for (int i = 1; i <= s; ++i) {
        if (i > 1) g_sum[i - 1] *= inv;
        for (int j = 2; j <= s / i; ++j) g_sum[i * j - 1] -= g_sum[i - 1] * f(j);
    }
    for (int i = 1; i < s; ++i) g_sum[i] += g_sum[i - 1];

    // 未知の G(x) (x > s) を 0 として Σ_{i<=x} f(i)G(floor(x/i)) の既知部分を一括計算。
    // x = floor(n/k) では ik <= m-s の項だけが残る。i >= 2 の項は小さい x から順に確定する。
    auto known = dirichlet_convolution_prefix_sums(n, f_sum, g_sum);
    for (int k = m - s; k >= 1; --k) {
        T rest = T(1) - known[m - k];
        for (int i = 2; i <= (m - s) / k; ++i) rest -= f(i) * g_sum[m - i * k];
        g_sum[m - k] = rest * inv;
    }
    return g_sum;
}
