#include "geometry/chebyshev_manhattan_dist.hpp"
#include "geometry/manhattan_mst.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Point> points(n);
    for (int i = 0; i < n; ++i) {
        points[i].x = i;
        std::cin >> points[i].y;
    }

    // (i, P_i) の最近点までの距離は、マンハッタン MST で i に接する最短辺の長さ。
    // 最近点 j への木上の道の最初の辺が (i,j) より重ければ、交換で木を軽くできてしまう。
    auto tree = manhattan_mst(points);
    std::vector<long> ans(n, std::numeric_limits<long>::max());
    for (auto [i, j] : tree.edges) {
        long d = manhattan_dist(points[i].x, points[i].y, points[j].x, points[j].y);
        ans[i] = std::min(ans[i], d);
        ans[j] = std::min(ans[j], d);
    }
    for (int i = 0; i < n; ++i) std::cout << ans[i] << (i + 1 == n ? '\n' : ' ');
}
