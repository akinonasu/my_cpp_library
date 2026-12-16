#include "geometry/geometry.hpp"

#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<Point> p(n);
    for (auto& a : p) std::cin >> a.x >> a.y;

    // 距離の二乗を整数のまま比較し、同距離なら先に見た小さい番号を残す。
    for (auto a : p) {
        int best = 0;
        for (int j = 1; j < n; ++j) {
            if (squared_distance(a, p[j]) > squared_distance(a, p[best])) best = j;
        }
        std::cout << best + 1 << '\n';
    }
}
