#include "geometry/minimum_enclosing_circle.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;

    // 全点を円の内部または円周上に含む最小の円から、半径だけを取り出す。
    auto circle = minimum_enclosing_circle(points);
    std::cout << std::fixed << std::setprecision(15) << circle.radius << '\n';
}
