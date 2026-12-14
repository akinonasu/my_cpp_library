#include "geometry/closest_pair.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<Point> points(n);
        for (auto& p : points) std::cin >> p.x >> p.y;
        // 同じ座標の 2 点も距離 0 の候補なので、重複を残す。
        auto [i, j] = closest_pair(points);
        std::cout << i << ' ' << j << '\n';
    }
}
