#include "graph/general_weighted_matching.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    while (m--) {
        int u, v;
        long w;
        std::cin >> u >> v >> w;
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    auto [weight, edges] = general_weighted_matching(g);
    // この問題の最大値は 250 × 10^6。
    std::cout << edges.size() << ' ' << long(weight) << '\n';
    for (auto [u, v] : edges) std::cout << u << ' ' << v << '\n';
}
