#include "graph/tree_dp.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    std::vector<long> cost(n);
    for (long& c : cost) std::cin >> c;

    // dp[v][0/1] は親への辺を v が塗らない / 塗るときの部分木の最小費用。
    auto [order, parent] = tree_order(g);
    std::vector<std::array<long, 2>> dp(n);
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        long total = 0;
        std::vector<long> saving;
        for (int u : g[v]) {
            if (u == parent[v]) continue;
            total += dp[u][1];
            saving.push_back(dp[u][1] - dp[u][0]);
        }

        // まず全ての子に任せ、v が引き受ける辺を節約額の大きい順に増やす。
        std::sort(saving.begin(), saving.end(), std::greater<>());
        dp[v] = {total, total + cost[v]};
        for (int t = 1; t <= int(saving.size()); ++t) {
            total -= saving[t - 1];
            for (int p = 0; p <= 1; ++p) {
                int moves = (t + p + k - 1) / k;
                dp[v][p] = std::min(dp[v][p], total + moves * cost[v]);
            }
        }
    }
    std::cout << dp[0][0] << '\n';
}
