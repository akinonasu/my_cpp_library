#include "geometry/euclidean_mst.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;
    for (auto [i, j] : euclidean_mst(points).edges) std::cout << i << ' ' << j << '\n';
}
