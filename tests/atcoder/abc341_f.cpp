#include "algorithm/knapsack.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    std::vector<int> w(n), order(n);
    std::vector<long> a(n), dp(n);
    for (int& x : w) std::cin >> x;
    for (long& x : a) std::cin >> x;
    std::iota(order.begin(), order.end(), 0);
    std::ranges::sort(order, {}, [&](int u) { return w[u]; });
    long ans = 0;
    for (int u : order) {
        // コマ1個から生まれる操作回数。遷移先の重みは必ず小さい。
        std::vector<KnapsackItem> items;
        for (int v : g[u]) {
            if (w[v] < w[u]) items.push_back({w[v], dp[v]});
        }
        dp[u] = 1 + knapsack_bounded_naive(w[u] - 1, items);
        ans += dp[u] * a[u];
    }
    std::cout << ans << '\n';
}
