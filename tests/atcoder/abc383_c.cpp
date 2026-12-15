#include "grid_graph/bfs.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w, d;
    std::cin >> h >> w >> d;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    Grid g(rows);

    // 全加湿器を同時に始点にすると、各マスの距離は最寄りの加湿器からの歩数になる。
    auto dist = grid_bfs(g, g.find_all('H'));
    int ans = 0;
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            // 壁や未到達のマスは -1。加湿器自身は距離 0 として数える。
            if (0 <= dist(r, c) && dist(r, c) <= d) ++ans;
        }
    }
    std::cout << ans << '\n';
}
