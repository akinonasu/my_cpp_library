#include "geometry/manhattan_mst.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;
    auto [cost, edges] = manhattan_mst(points);
    // 各辺は最大 2×10^9、辺数は 2×10^5 未満なので総和は long に収まる。
    std::cout << long(cost) << '\n';
    for (auto [u, v] : edges) std::cout << u << ' ' << v << '\n';
}
