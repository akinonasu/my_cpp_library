#include "geometry/polygon_moments.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<Point> p(n);
    for (auto& a : p) std::cin >> a.x >> a.y;

    PolygonMoments polygon(p);
    std::cout << std::fixed << std::setprecision(15);
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        // 反時計回りなので、u から v まで順に進む側が有向直線 u → v の右側。
        if (v < u) v += n;
        auto [x, y] = polygon.slice(u - 1, v).centroid();
        std::cout << x << ' ' << y << '\n';
    }
}
