#include "geometry/minimum_enclosing_circle.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;
    auto [circle, boundary] = minimum_enclosing_circle_with_boundary(points);
    for (bool on : boundary) std::cout << int(on);
    std::cout << '\n';
}
