#include "graph/tree_diameter.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        long w;
        std::cin >> u >> v >> w;
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }

    // 直径の長さに続けて、経路上の頂点数と頂点列を出力する。
    auto d = tree_diameter(g);
    std::cout << d.length << ' ' << d.path.size() << '\n';
    for (int i = 0; i < int(d.path.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << d.path[i];
    }
    std::cout << '\n';
}
