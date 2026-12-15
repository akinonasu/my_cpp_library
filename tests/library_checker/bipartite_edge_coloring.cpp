#include "graph/bipartite_edge_coloring.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int l, r, m;
    std::cin >> l >> r >> m;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;
    auto [k, color] = bipartite_edge_coloring(l, r, edges);
    std::cout << k << '\n';
    for (int c : color) std::cout << c << '\n';
}
