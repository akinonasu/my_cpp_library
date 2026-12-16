#include "geometry/chebyshev_manhattan_dist.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    ManhattanFarthest points;
    for (int i = 0; i < n; ++i) {
        long x, y;
        std::cin >> x >> y;
        points.add(x, y);
    }

    // 登録した点の間の最大マンハッタン距離を求める。全て同じ座標でも答えは 0。
    std::cout << points.diameter() << '\n';
}
