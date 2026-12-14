#include "graph/general_matching.hpp"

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

    // 最大マッチングの辺数に続けて、各辺の両端を 1 回ずつ出力する。
    auto pairs = general_matching(g);
    std::cout << pairs.size() << '\n';
    for (auto [u, v] : pairs) std::cout << u << ' ' << v << '\n';
}
