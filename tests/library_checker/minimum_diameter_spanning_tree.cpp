#include "graph/minimum_diameter_spanning_tree.hpp"
#include <iostream>
#include <tuple>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::tuple<int, int, long>> edges(m);
    for (auto& [u, v, w] : edges) std::cin >> u >> v >> w;

    auto [diameter, ids] = minimum_diameter_spanning_tree(n, edges);
    std::cout << diameter << '\n';
    for (int i = 0; i < n - 1; ++i) {
        if (i) std::cout << ' ';
        std::cout << ids[i];
    }
    std::cout << '\n';
}
