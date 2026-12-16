#include "grid_graph/grid_tiling.hpp"

#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w;
    std::cin >> h >> w;
    auto board = StringGrid::read(h, w);

    // 確定した黒マスだけを囲む最小長方形を求める。黒マスは少なくとも 1 つある。
    auto black = board;
    for (auto& row : black.g) std::replace(row.begin(), row.end(), '?', '.');
    auto box = black.bounding_box();

    // 長方形の内側に白マスがなければ、内側の ? だけを黒く塗ればよい。
    auto inside = board.subgrid(box.r1, box.c1, box.r2, box.c2);
    std::cout << (inside.count('.') == 0 ? "Yes" : "No") << '\n';
}
