#include "geometry/convex_hull.hpp"
#include "geometry/lattice_points.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (auto& [x, y] : points) std::cin >> x >> y;

    // 最短の塀は凸包。内部と周上の格子点を数え、すでにある杭を除く。
    auto fence = convex_hull(points);
    std::cout << interior_lattice_points(fence) + boundary_lattice_points(fence) - n << '\n';
}
