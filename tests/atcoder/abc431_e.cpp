#include "graph/bfs.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 進行方向は右・下・左・上の順。鏡 A, B, C のそれぞれについて反射後の向きを持つ。
    constexpr int dr[] = {0, 1, 0, -1};
    constexpr int dc[] = {1, 0, -1, 0};
    constexpr int reflect[3][4] = {{0, 1, 2, 3}, {1, 0, 3, 2}, {3, 2, 1, 0}};
    int t;
    std::cin >> t;
    while (t--) {
        int h, w;
        std::cin >> h >> w;
        auto id = [&](int i, int j, int d) { return 4 * (i * w + j) + d; };
        int goal = 4 * h * w;
        std::vector<std::vector<std::pair<int, long>>> g(goal + 1);
        for (int i = 0; i < h; ++i) {
            std::string row;
            std::cin >> row;
            for (int j = 0; j < w; ++j) {
                for (int d = 0; d < 4; ++d) {
                    // このマスへ向き d で入る。今の鏡で進めば 0、置き換えれば 1。
                    auto& edges = g[id(i, j, d)];
                    edges.reserve(3);
                    for (int type = 0; type < 3; ++type) {
                        int out = reflect[type][d];
                        int r = i + dr[out], c = j + dc[out];
                        int cost = type != row[j] - 'A';
                        if (r == h - 1 && c == w) edges.emplace_back(goal, cost);
                        else if (0 <= r && r < h && 0 <= c && c < w) edges.emplace_back(id(r, c, out), cost);
                    }
                }
            }
        }
        std::cout << zero_one_bfs(g, id(0, 0, 0))[goal] << '\n';
    }
}
