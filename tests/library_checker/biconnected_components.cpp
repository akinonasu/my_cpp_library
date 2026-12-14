#include "graph/block_cut_forest.hpp"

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

    // 関節点は所属する各成分に、孤立点は単独の成分に含める。
    auto blocks = block_cut_forest(g).blocks;
    std::cout << blocks.size() << '\n';
    for (const auto& block : blocks) {
        std::cout << block.size();
        for (int v : block) std::cout << ' ' << v;
        std::cout << '\n';
    }
}
