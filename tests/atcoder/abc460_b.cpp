#include "geometry/circle_intersections.hpp"
#include "geometry/geometry.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        Point a, b;
        long r, s;
        std::cin >> a.x >> a.y >> r >> b.x >> b.y >> s;
        std::cout << (circumferences_intersect(a, r, b, s) ? "Yes" : "No") << '\n';
    }
}
