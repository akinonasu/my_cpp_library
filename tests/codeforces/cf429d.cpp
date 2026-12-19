#include "geometry/closest_pair.hpp"
#include "geometry/geometry.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<Point> points;
    points.reserve(n);
    long sum = 0;
    for (int i = 1; i <= n; ++i) {
        long a;
        std::cin >> a;
        sum += a;
        // 区間和は累積和の差なので、目的関数は点 (i, sum) 同士の距離の二乗。
        points.emplace_back(i, sum);
    }

    // i, j は 1 始まりなので、累積和の初期値 (0, 0) は候補に入れない。
    const auto [i, j] = closest_pair(points);
    std::cout << static_cast<long>(squared_distance(points[i], points[j])) << '\n';
}
