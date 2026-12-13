#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <numeric>
#include <vector>
#include "../../data_structure/fenwick_tree/fenwick_tree.hpp"

// 長さ k の狭義単調増加部分列の個数。strict = false で広義。添字列が異なれば別に数える。
// k >= 0。k = 0 は 1 通り、k > n は 0 通り。n = a.size() は int に収まり、comp は狭義弱順序。
// Mint{} は 0。途中の加算も Mint で表せること（剰余なら ModInt を指定）。
// 比較・加算が O(1) のとき、1 <= k <= n なら時間 O(kn log(n+1))、追加空間 O(n)。それ以外は O(1)。
template <class Mint = long, class T, class Comp = std::less<T>>
Mint count_increasing_subsequences(const std::vector<T>& a, int k, bool strict = true, Comp comp = {}) {
    assert(k >= 0);
    int n = int(a.size());
    if (k == 0) return Mint(1);
    if (k > n) return Mint{};
    if (k == 1) return Mint(n);

    std::vector<int> order(n), rank(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) { return comp(a[i], a[j]); });
    int m = 0;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || comp(a[order[i - 1]], a[order[i]])) ++m;
        rank[order[i]] = m - 1;
    }
    if (strict && k > m) return Mint{};

    // 長さ len の末尾を i とすると、後ろに k-len 個の位置を残す必要がある。
    // dp[j] は i = len-1+j で終わる個数。i までの結果を登録してから i+1 で終わる個数に更新。
    std::vector<Mint> dp(n - k + 1, Mint(1));
    for (int len = 1; len < k; ++len) {
        FenwickTree<Mint> bit(m);
        for (int j = 0; j <= n - k; ++j) {
            bit.add(rank[len - 1 + j], dp[j]);
            dp[j] = bit.sum(rank[len + j] + !strict);
        }
    }
    Mint ans{};
    for (const auto& ways : dp) ans += ways;
    return ans;
}
