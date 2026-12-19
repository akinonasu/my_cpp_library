#include "geometry/geometry.hpp"
#include "geometry/minkowski_sum.hpp"
#include "geometry/polygon.hpp"

#include <array>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::array<std::vector<Point>, 3> cities;
    for (auto& city : cities) {
        int n;
        if (!(std::cin >> n)) return 0;
        city.resize(n);
        for (auto& p : city) std::cin >> p.x >> p.y;
    }

    // 各都市から一点ずつ選んだ座標の和全体は、3 つの凸多角形のミンコフスキー和。
    const auto sum = minkowski_sum(minkowski_sum(cities[0], cities[1]), cities[2]);
    int q;
    std::cin >> q;
    while (q--) {
        Point p;
        std::cin >> p.x >> p.y;
        // 重心を 3 倍して整数のまま判定する。境界上も可。
        std::cout << (point_in_convex_polygon(sum, p * 3) != 0 ? "YES\n" : "NO\n");
    }
}
