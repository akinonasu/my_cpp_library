#include "graph/small_cycles.hpp"

#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g[u - 1].push_back(v - 1);
        g[v - 1].push_back(u - 1);
    }

    // 各三角形につき 1 回だけ呼ばれるので、頂点番号の順序を調べる必要はない。
    int count = 0;
    enumerate_triangles(g, [&](int, int, int) { ++count; });
    std::cout << count << '\n';
}
