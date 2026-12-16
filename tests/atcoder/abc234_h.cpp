#include "geometry/enumerate_close_pairs.hpp"
#include "geometry/geometry.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;

    // 距離がちょうど k の組も含む。既に辞書順なので、添字だけ 1 始まりに直す。
    auto pairs = enumerate_close_pairs(points, k);
    std::cout << pairs.size() << '\n';
    for (auto [i, j] : pairs) std::cout << i + 1 << ' ' << j + 1 << '\n';
}
