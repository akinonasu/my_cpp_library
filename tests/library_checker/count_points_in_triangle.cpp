#include "geometry/triangle_point_counter.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    std::cin >> n;
    std::vector<Point> vertices(n);
    for (auto& p : vertices) std::cin >> p.x >> p.y;
    std::cin >> m;
    std::vector<Point> points(m);
    for (auto& p : points) std::cin >> p.x >> p.y;
    TrianglePointCounter counter(vertices, points);
    std::cin >> q;
    while (q--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        std::cout << counter.count(a, b, c) << '\n';
    }
}
