#include "grid_graph/grid_tiling.hpp"

#include <iostream>
#include <vector>

int main() {
    int n, h, w;
    std::cin >> n >> h >> w;
    std::vector<StringGrid> tiles;
    for (int i = 0; i < n; ++i) {
        int a, b;
        std::cin >> a >> b;
        tiles.emplace_back(a, b, '#');
    }

    // can_tile は渡したピースを全て使う。使うタイルだけを選び、回転と配置を任せる。
    StringGrid board(h, w);
    for (int mask = 1; mask < (1 << n); ++mask) {
        std::vector<StringGrid> pieces;
        for (int i = 0; i < n; ++i) {
            if (mask >> i & 1) pieces.push_back(tiles[i]);
        }
        if (board.can_tile(pieces)) {
            std::cout << "Yes\n";
            return 0;
        }
    }
    std::cout << "No\n";
}
