#include "../../graph/spanning_tree/minimum_steiner_tree.hpp"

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
    int k;
    std::cin >> k;
    std::vector<int> terminals(k);
    for (int& v : terminals) std::cin >> v;
    auto [cost, ids] = minimum_steiner_tree(n, edges, terminals);
    std::cout << cost << ' ' << ids.size() << '\n';
    for (int i = 0; i < int(ids.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << ids[i];
    }
    std::cout << '\n';
}
