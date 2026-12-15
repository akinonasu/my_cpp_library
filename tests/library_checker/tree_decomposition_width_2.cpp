#include "graph/tree_decomposition_width_2.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string p, tw;
    int n, m;
    std::cin >> p >> tw >> n >> m;
    std::vector<std::vector<int>> g(n);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    auto [width, bags, parent] = tree_decomposition_width_2(g);
    if (width == -1) {
        std::cout << "-1\n";
        return 0;
    }
    std::cout << "s td " << n << ' ' << width << ' ' << n << '\n';
    for (int i = 0; i < n; ++i) {
        std::cout << "b " << i + 1;
        for (int v : bags[i]) std::cout << ' ' << v + 1;
        std::cout << '\n';
    }
    for (int i = 0; i + 1 < n; ++i) std::cout << i + 1 << ' ' << parent[i] + 1 << '\n';
}
