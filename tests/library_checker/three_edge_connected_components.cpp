#include "graph/three_edge_connected_components.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> g(n);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    auto groups = three_edge_connected_components(g);
    std::cout << groups.size() << '\n';
    for (const auto& group : groups) {
        std::cout << group.size();
        for (int v : group) std::cout << ' ' << v;
        std::cout << '\n';
    }
}
