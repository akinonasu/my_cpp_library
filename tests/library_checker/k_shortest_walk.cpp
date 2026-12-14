#include "../../graph/shortest_path/k_shortest_walk.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, s, t, k;
    std::cin >> n >> m >> s >> t >> k;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long cost;
        std::cin >> u >> v >> cost;
        g[u].emplace_back(v, cost);
    }
    auto ans = k_shortest_walk(g, s, t, k);
    for (int i = 0; i < k; ++i) std::cout << (i < int(ans.size()) ? ans[i] : -1) << '\n';
}
