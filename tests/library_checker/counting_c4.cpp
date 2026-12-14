#include "graph/small_cycles.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;
    auto ans = count_four_cycles_per_edge(n, edges);
    for (int i = 0; i < m; ++i) std::cout << ans[i] << (i + 1 == m ? '\n' : ' ');
}
