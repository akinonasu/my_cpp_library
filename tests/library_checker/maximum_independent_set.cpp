#include "graph/maximum_independent_set.hpp"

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
        // 無向辺は関数内で両方向に展開されるため、片方向だけ記録する。
        g[u].push_back(v);
    }

    auto vertices = maximum_independent_set(g);
    std::cout << vertices.size() << '\n';
    for (int i = 0; i < int(vertices.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << vertices[i];
    }
    std::cout << '\n';
}
