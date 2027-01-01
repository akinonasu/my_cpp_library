#include "graph/bipartite_matching.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    // 各頂点を左右に複製し、無向辺 uv を u_L--v_R, v_L--u_R に変える。
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    // コピーの最大独立集合を選び、元の各頂点に選んだコピー数×1013を割り当てる。
    int matched = int(bipartite_matching(g, n).size());
    std::cout << 1013L * (2 * n - matched) << '\n';
}
