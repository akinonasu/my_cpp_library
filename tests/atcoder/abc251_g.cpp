#include "geometry/convex_hull.hpp"
#include "geometry/convex_support.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> poly(n);
    for (auto& p : poly) std::cin >> p.x >> p.y;
    int m;
    std::cin >> m;
    std::vector<Point> shifts(m);
    for (auto& s : shifts) std::cin >> s.x >> s.y;
    auto hull = convex_hull(shifts);

    // 反時計回りの辺の左側が内側。内向きの法線との内積が最大の移動だけを残す。
    std::vector<Point> normal(n);
    std::vector<long> limit(n);
    for (int i = 0; i < n; ++i) {
        Point edge = poly[(i + 1) % n] - poly[i];
        normal[i] = {-edge.y, edge.x};
        Point shift = hull[convex_support(hull, normal[i])];
        limit[i] = dot(normal[i], poly[i] + shift);
    }

    int q;
    std::cin >> q;
    while (q--) {
        Point p;
        std::cin >> p.x >> p.y;
        bool inside = true;
        for (int i = 0; i < n; ++i) {
            if (dot(normal[i], p) < limit[i]) {
                inside = false;
                break;
            }
        }
        std::cout << (inside ? "Yes" : "No") << '\n';
    }
}
