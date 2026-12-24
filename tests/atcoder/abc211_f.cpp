#include "algorithm/plane_sweap.hpp"
#include "geometry/polygon.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    RectangleAddPointGet<int> cover;
    while (n--) {
        int m;
        std::cin >> m;
        std::vector<Point> poly(m);
        for (auto& [x, y] : poly) std::cin >> x >> y;

        // 右向きの半直線が横切る縦辺を数える。反時計回りなら上向きは +1、下向きは -1。
        int ccw = signed_area2(poly) > 0 ? 1 : -1;
        for (int i = 0; i < m; i += 2) {
            auto [x, y] = poly[i];
            long next_y = poly[i + 1].y;
            int sign = y < next_y ? ccw : -ccw;
            cover.add_rect(0, x, std::min(y, next_y), std::max(y, next_y), sign);
        }
    }

    int q;
    std::cin >> q;
    while (q--) {
        int x, y;
        std::cin >> x >> y;
        // (x+0.5, y+0.5) は整数格子の辺に乗らないので、属するマス (x, y) でよい。
        cover.add_query(x, y);
    }
    for (int count : cover.solve()) std::cout << count << '\n';
}
