#include "geometry/geometry.hpp"
#include "geometry/segment_distance.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numbers>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    Point center, first;
    if (!(std::cin >> n >> center.x >> center.y >> first.x >> first.y)) return 0;

    // 回転でできる円環の外半径は最遠頂点、内半径は最寄りの辺で決まる。
    auto outer2 = squared_distance(center, first);
    long double inner = std::numeric_limits<long double>::infinity();
    Point prev = first;
    for (int i = 1; i < n; ++i) {
        Point p;
        std::cin >> p.x >> p.y;
        outer2 = std::max(outer2, squared_distance(center, p));
        inner = std::min(inner, point_segment_distance(center, prev, p));
        prev = p;
    }
    inner = std::min(inner, point_segment_distance(center, prev, first));

    const long double area = std::numbers::pi_v<long double> * (static_cast<long double>(outer2) - inner * inner);
    std::cout << std::fixed << std::setprecision(15) << area << '\n';
}
