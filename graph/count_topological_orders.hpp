#pragma once
#include <bit>
#include <cassert>
#include <vector>

// 有向グラフのトポロジカル順序の個数。閉路があれば 0、頂点数 0 なら 1。多重辺も可。
// 0 <= n <= 20。各状態の値は最大 20! で long に収まる。
// 辺数 m として時間 O(m + n 2^n)、追加空間 O(2^n)。
inline long count_topological_orders(const std::vector<std::vector<int>>& g) {
    assert(g.size() <= 20);
    int n = int(g.size());
    std::vector<int> pred(n);
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) {
            assert(0 <= v && v < n);
            pred[v] |= 1 << u;
        }
    }

    // dp[s] は、先頭に集合 s の頂点を並べる方法の数。
    int all = (1 << n) - 1;
    std::vector<long> dp(all + 1);
    dp[0] = 1;
    for (int s = 0; s < all; ++s) {
        if (dp[s] == 0) continue;
        int rest = all ^ s;
        for (int b = rest; b; b &= b - 1) {
            int v = std::countr_zero(unsigned(b));
            if ((pred[v] & rest) == 0) dp[s | (1 << v)] += dp[s];
        }
    }
    return dp[all];
}
