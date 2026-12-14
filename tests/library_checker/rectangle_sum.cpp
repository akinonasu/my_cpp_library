#include "algorithm/plane_sweap.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    RectangleSum<long> points;
    while (n--) {
        long x, y, w;
        std::cin >> x >> y >> w;
        points.add_point(x, y, w);
    }
    while (q--) {
        long l, d, r, u;
        std::cin >> l >> d >> r >> u;
        // 入力の左下・右上を、軸ごとの半開区間 [l, r) × [d, u) に並べ替える。
        points.add_query(l, r, d, u);
    }
    for (long sum : points.solve()) std::cout << sum << '\n';
}
