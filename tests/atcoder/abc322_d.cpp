#include "grid_graph/grid_tiling.hpp"

#include <iostream>
#include <vector>

int main() {
    std::vector<StringGrid> pieces(3);
    for (auto& piece : pieces) piece = StringGrid::read(4, 4);

    // 既定では回転も裏返しも許すので、裏返しだけを禁止する。
    StringGrid board(4, 4);
    bool ok = board.can_tile(pieces, {.allow_flip = false});
    std::cout << (ok ? "Yes" : "No") << '\n';
}
