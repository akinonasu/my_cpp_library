#include "graph/dominator_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s;
    std::cin >> n >> m >> s;
    std::vector<std::vector<int>> g(n);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
    }

    // 始点の親は始点自身、始点から到達できない頂点の親は -1。
    auto parent = dominator_tree(g, s);
    for (int i = 0; i < n; ++i) std::cout << parent[i] << (i + 1 == n ? '\n' : ' ');
}
