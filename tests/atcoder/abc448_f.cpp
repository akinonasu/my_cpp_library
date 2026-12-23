#include "algorithm/mo.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> points(n);
    for (auto& [x, y] : points) std::cin >> x >> y;

    // 幅 80000 の帯を蛇行すれば、出発点に戻るまでのマンハッタン距離は 98.8 億以下。
    auto order = mo_order(points, 80000);
    std::rotate(order.begin(), std::find(order.begin(), order.end(), 0), order.end());
    for (int i = 0; i < n; ++i) std::cout << order[i] + 1 << (i + 1 == n ? '\n' : ' ');
}
