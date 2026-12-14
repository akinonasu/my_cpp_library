#include "algorithm/plane_sweap.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    PointAddRectangleSum<long> points;
    auto add_point = [&] {
        long x, y, w;
        std::cin >> x >> y >> w;
        points.add_point(x, y, w);
    };
    while (n--) add_point();
    // 追加と矩形和を入力順に登録すると、各時点までの点だけが集計される。
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            add_point();
        } else {
            long l, d, r, u;
            std::cin >> l >> d >> r >> u;
            points.add_query(l, r, d, u);
        }
    }
    for (long sum : points.solve()) std::cout << sum << '\n';
}
