#include "geometry/geometry.hpp"

#include <iostream>

int main() {
    Point a, b, c;
    std::cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;

    // 各頂点から出る 2 辺の内積が 0 なら、その頂点の角は直角。
    bool right = dot(b - a, c - a) == 0 || dot(c - b, a - b) == 0 || dot(a - c, b - c) == 0;
    std::cout << (right ? "Yes" : "No") << '\n';
}
