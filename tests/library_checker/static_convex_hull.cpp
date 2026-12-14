#include "geometry/convex_hull.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<Point> points(n);
        for (auto& p : points) std::cin >> p.x >> p.y;
        // 重複点と辺の途中の点を除き、反時計回りに頂点だけを出力する。
        auto hull = convex_hull(points);
        std::cout << hull.size() << '\n';
        for (auto p : hull) std::cout << p.x << ' ' << p.y << '\n';
    }
}
