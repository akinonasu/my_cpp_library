#include "geometry/point_operations.hpp"

#include <iostream>
#include <set>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<Point> towns(n);
    for (auto& p : towns) std::cin >> p.x >> p.y;

    // 同じ向きなら同じ魔法の繰り返しで到達できる。帰りは逆向きの別の魔法。
    std::set<Point> spells;
    for (auto from : towns) {
        for (auto to : towns) {
            if (from != to) spells.insert(primitive_direction(to - from));
        }
    }
    std::cout << spells.size() << '\n';
}
