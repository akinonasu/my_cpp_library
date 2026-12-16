#include "grid_graph/bfs.hpp"
#include "grid_graph/neighbors.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    Grid g(rows);

    // 別の人の視線を遮らないように、通行禁止の印は元の盤面とは別に書き込む。
    auto safe = g;
    for (char arrow : std::string("^>v<")) {
        int d = dir_index(arrow);
        for (auto [r, c] : g.find_all(arrow)) {
            safe(r, c) = '#';
            r += dr4[d];
            c += dc4[d];
            while (g.in(r, c) && g(r, c) == '.') {
                safe(r, c) = '#';
                r += dr4[d];
                c += dc4[d];
            }
        }
    }
    auto dist = grid_bfs(safe, g.find('S'));
    std::cout << dist[g.find('G')] << '\n';
}
