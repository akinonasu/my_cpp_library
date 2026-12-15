#include "graph/max_flow.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> grid(h);
    for (auto& row : grid) std::cin >> row;

    int source = h * w, sink = source + 1;
    MaxFlow flow(sink + 1);
    int plus = 0;
    const int inf = h * w + 1;
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
            if (grid[i][j] == '#') continue;
            int v = i * w + j;

            // 始点側を消すマスとする。消した + と残した - がそれぞれ 1 点の損失。
            if (grid[i][j] == '+') {
                ++plus;
                flow.add_edge(v, sink, 1);
            } else {
                flow.add_edge(source, v, 1);
            }

            // 消したマスから左右・下に進めるなら、移動先も必ず消える。
            // 全マスを消す損失より大きい容量にすれば、この辺は最小カットに入らない。
            if (j > 0 && grid[i][j - 1] != '#') flow.add_edge(v, v - 1, inf);
            if (j + 1 < w && grid[i][j + 1] != '#') flow.add_edge(v, v + 1, inf);
            if (i + 1 < h && grid[i + 1][j] != '#') flow.add_edge(v, v + w, inf);
        }
    }
    std::cout << plus - flow.flow(source, sink) << '\n';
}
