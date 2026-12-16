#include "geometry/polygon.hpp"

#include <iostream>
#include <vector>

int main() {
    std::vector<Point> polygon(4);
    for (auto& p : polygon) std::cin >> p.x >> p.y;

    // 頂点は周順のまま渡す。内角がすべて 180 度未満かを調べるので strict を真にする。
    std::cout << (is_convex(polygon, true) ? "Yes" : "No") << '\n';
}
