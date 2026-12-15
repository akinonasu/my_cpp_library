#include "graph/frequency_table_of_tree_distance.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    auto ans = frequency_table_of_tree_distance(g);
    for (int d = 1; d < n; ++d) {
        if (d > 1) std::cout << ' ';
        std::cout << ans[d];
    }
    std::cout << '\n';
}
