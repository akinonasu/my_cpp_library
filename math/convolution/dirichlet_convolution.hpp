#pragma once
#include <cassert>
#include <iterator>
#include <limits>
#include <vector>
#include "../kth_root_integer.hpp"

// floor(n/k) (1 <= k <= n) の異なる値 x を昇順に並べ、その各点での累積和
// F(x) = Σ_{i<=x} f(i), G(x) = Σ_{j<=x} g(j) から、同じ順に Σ_{ij<=x} f(i)g(j) を返す。
// n >= 0、商の個数は int、途中の値は T に収まること。n = 0 なら入出力は空。
// 時間 O(n^(2/3)+1)、追加空間 O(√n+1)。
template <class T>
std::vector<T> dirichlet_convolution_prefix_sums(long n, const std::vector<T>& f_sum, const std::vector<T>& g_sum) {
    assert(n >= 0);
    long root = kth_root_integer(n);
    long count = root + n / (root + 1);
    assert(count <= std::numeric_limits<int>::max() && std::ssize(f_sum) == count && f_sum.size() == g_sum.size());
    int s = int(root), m = int(count);
    std::vector<T> f(s + 1), g(s + 1), diff(m), ans(m);
    for (int i = 1; i <= s; ++i) {
        f[i] = f_sum[i - 1] - (i == 1 ? T{} : f_sum[i - 2]);
        g[i] = g_sum[i - 1] - (i == 1 ? T{} : g_sum[i - 2]);
    }

    // 小さい因子を i に固定する。j <= d は積ごとに寄与が始まる位置に加算。
    // ij > s のとき、ij 以上の商は floor(n/(ij)) 個。
    for (int i = 1; i <= s; ++i) {
        long q = n / i;
        int d = q / i >= i ? int(kth_root_integer(q)) : i;
        auto pos = [&](int j) { return long(i) * j <= s ? i * j - 1 : m - int(q / j); };
        diff[pos(i)] += f[i] * g[i];
        for (int j = i + 1; j <= d; ++j) diff[pos(j)] += f[i] * g[j] + f[j] * g[i];

        // j > d は x = floor(n/k) ごとに d < j <= floor(q/k) をまとめる。
        // i <= ∛n なら両ループで O(√(n/i))、それ以外は O(1 + n/i²)。
        int last = int(q / (d + 1));
        // 全ての k に共通な j <= d の分は、差分配列で一度だけ引く。
        if (last) diff[m - last] -= f[i] * g_sum[d - 1] + f_sum[d - 1] * g[i];
        for (int k = 1; k <= last; ++k) {
            int t = long(i) * k <= m - s ? m - i * k : int(q / k) - 1;
            ans[m - k] += f[i] * g_sum[t] + f_sum[t] * g[i];
        }
    }
    T prefix{};
    for (int i = 0; i < m; ++i) {
        prefix += diff[i];
        ans[i] += prefix;
    }
    return ans;
}
