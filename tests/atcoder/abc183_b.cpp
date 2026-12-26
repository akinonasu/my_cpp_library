#include "geometry/line_intersections.hpp"

#include <iomanip>
#include <iostream>

int main() {
    Point start, goal;
    std::cin >> start.x >> start.y >> goal.x >> goal.y;

    // ゴールを x 軸の反対側に映すと、反射する軌道は 1 本の直線になる。
    Point mirror{goal.x, -goal.y};
    auto hit = line_intersection(start, mirror, {0, 0}, {1, 0});
    std::cout << std::fixed << std::setprecision(10) << hit.points[0].x << '\n';
}
