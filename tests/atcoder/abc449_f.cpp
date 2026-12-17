#include "geometry/rectangle_coverage_areas.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long grid_h, grid_w, h, w;
    int n;
    std::cin >> grid_h >> grid_w >> h >> w >> n;
    long rows = grid_h - h + 1, cols = grid_w - w + 1;
    std::vector<std::array<long, 4>> forbidden(n);
    for (auto& rect : forbidden) {
        long r, c;
        std::cin >> r >> c;
        // 黒マスは 1 始まりのまま。これを含む窓の左上は 0 始まりで [r-h,r) × [c-w,c)。
        rect = {std::max(0L, r - h), std::min(rows, r), std::max(0L, c - w), std::min(cols, c)};
    }

    // 左上の候補を単位正方形とみなし、黒マスを 1 つ以上含む候補を重複なく引く。
    std::cout << rows * cols - long(rectangle_coverage_areas(forbidden, 1)[0]) << '\n';
}
