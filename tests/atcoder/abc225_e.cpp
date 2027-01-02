#include "geometry/arg_sort.hpp"
#include "geometry/point_operations.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<Point, Point>> ranges(n);
    for (auto& [lo, hi] : ranges) {
        long x, y;
        std::cin >> x >> y;
        // 原点から見える角度の両端。同じ方向を長さで区別しないよう正規化する。
        lo = primitive_direction({x, y - 1});
        hi = primitive_direction({x - 1, y});
    }
    ArgLess less;
    std::sort(ranges.begin(), ranges.end(), [&](const auto& a, const auto& b) { return less(a.second, b.second); });
    Point last{1, 0};
    int ans = 0;
    for (auto [lo, hi] : ranges) {
        if (less(lo, last)) continue;  // 境界の接触は許される。
        last = hi;
        ++ans;
    }
    std::cout << ans << '\n';
}
