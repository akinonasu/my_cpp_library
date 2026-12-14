#include "geometry/farthest_pair.hpp"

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
        // 全点が同じ座標でも、異なる 2 つの入力添字を返す。
        auto [i, j] = farthest_pair(points);
        std::cout << i << ' ' << j << '\n';
    }
}
