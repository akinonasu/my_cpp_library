#include "geometry/real_geometry.hpp"

#include <iomanip>
#include <iostream>
#include <numbers>

int main() {
    int n;
    Point p, opposite;
    std::cin >> n >> p.x >> p.y >> opposite.x >> opposite.y;

    // 対頂点の中点が中心。中心のまわりに反時計回りに 1 頂点ぶん進める。
    RealPoint center{(p.x + opposite.x) / 2.0L, (p.y + opposite.y) / 2.0L};
    auto next = rotate_point(p, 2 * std::numbers::pi_v<long double> / n, center);
    std::cout << std::fixed << std::setprecision(10) << next.x << ' ' << next.y << '\n';
}
