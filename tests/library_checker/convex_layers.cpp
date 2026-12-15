#include "geometry/convex_layers.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;
    for (int layer : convex_layers(points)) std::cout << layer << '\n';
}
