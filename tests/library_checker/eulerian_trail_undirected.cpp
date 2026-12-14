#include "graph/eulerian_trail.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        std::vector<std::pair<int, int>> edges(m);
        for (auto& [u, v] : edges) std::cin >> u >> v;
        auto path = eulerian_trail(n, edges, false);
        if (!path.ok) {
            std::cout << "No\n";
            continue;
        }
        // 辺がない場合も頂点を 1 つ出力し、辺番号の行を空にする。
        std::cout << "Yes\n";
        for (int i = 0; i <= m; ++i) std::cout << path.vertices[i] << (i == m ? '\n' : ' ');
        for (int i = 0; i < m; ++i) {
            if (i) std::cout << ' ';
            std::cout << path.edges[i];
        }
        std::cout << '\n';
    }
}
