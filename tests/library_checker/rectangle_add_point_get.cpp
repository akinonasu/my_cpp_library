#include "algorithm/plane_sweap.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    PointAddRectangleSum<long> diff;
    auto add_rect = [&] {
        long l, d, r, u, w;
        std::cin >> l >> d >> r >> u >> w;
        // [l, r) × [d, u) の加算を四隅の差分に変換する。
        diff.add_point(l, d, w);
        diff.add_point(r, d, -w);
        diff.add_point(l, u, -w);
        diff.add_point(r, u, w);
    };
    while (n--) add_rect();
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 0) {
            add_rect();
        } else {
            long x, y;
            std::cin >> x >> y;
            // この時点までの差分を (x, y) を含めて累積する。
            diff.add_query(0, x + 1, 0, y + 1);
        }
    }
    for (long sum : diff.solve()) std::cout << sum << '\n';
}
