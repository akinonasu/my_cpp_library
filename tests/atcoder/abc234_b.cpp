#include "geometry/farthest_pair.hpp"
#include "geometry/geometry.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;

    // 最遠点対は元の配列の添字で返る。長さに直すための平方根は最後の 1 回だけ。
    auto [i, j] = farthest_pair(points);
    long double d2 = squared_distance(points[i], points[j]);
    std::cout << std::fixed << std::setprecision(10) << std::sqrt(d2) << '\n';
}
