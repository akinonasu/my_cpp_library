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

    // 全非常口からの多始点 BFS。距離が 1 ずつ減る矢印をたどれば、必ず最短で脱出できる。
    auto dist = grid_bfs(g, g.find_all('E'));
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            if (g(r, c) != '.') continue;
            for (int d = 0; d < 4; ++d) {
                // 盤外も壁と同じ -1 として扱う。dr4, dc4 の順は上・右・下・左。
                if (dist.get_or(r + dr4[d], c + dc4[d], -1) != dist(r, c) - 1) continue;
                rows[r][c] = "^>v<"[d];
                break;
            }
        }
        std::cout << rows[r] << '\n';
    }
}
