#include "geometry/polygon.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> poly(n);
    for (auto& p : poly) std::cin >> p.x >> p.y;

    // 狭義凸多角形の頂点が反時計回りに並ぶので、入力順のまま各点を O(log n) で判定できる。
    constexpr const char* label[] = {"OUT", "ON", "IN"};
    int q;
    std::cin >> q;
    while (q--) {
        Point p;
        std::cin >> p.x >> p.y;
        std::cout << label[point_in_convex_polygon(poly, p)] << '\n';
    }
}
