#include "geometry/rectangle_coverage_areas.hpp"

#include <array>
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::array<long, 4>> sheets(n);
    for (auto& [xl, xr, yl, yr] : sheets) std::cin >> xl >> xr >> yl >> yr;

    // 1 枚以上に覆われた面積だけが必要。境界を含めるかどうかで面積は変わらない。
    auto areas = rectangle_coverage_areas(sheets, 1);
    std::cout << long(areas[0]) << '\n';
}
