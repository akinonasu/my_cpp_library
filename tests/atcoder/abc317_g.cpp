#include "graph/bipartite_edge_coloring.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    // 各マスを「行」と「値」を結ぶ辺にする。同じ行に同じ値が複数回あれば多重辺になる。
    std::vector<std::pair<int, int>> edges;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int x;
            std::cin >> x;
            edges.emplace_back(i, x - 1);
        }
    }

    // 両側とも全頂点の次数が M なので、各色は各行・各値に 1 回ずつ現れる。色を移動先の列とする。
    auto [width, color] = bipartite_edge_coloring(n, n, edges);
    std::vector ans(n, std::vector<int>(width));
    for (int e = 0; e < int(edges.size()); ++e) {
        auto [row, value] = edges[e];
        ans[row][color[e]] = value + 1;
    }
    std::cout << "Yes\n";
    for (const auto& row : ans) {
        for (int j = 0; j < m; ++j) std::cout << row[j] << (j + 1 == m ? '\n' : ' ');
    }
}
