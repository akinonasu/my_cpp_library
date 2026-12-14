#include "algorithm/plane_sweap.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    // 各矩形の重みと共通面積の積を 128 bit で合計し、出力時にだけ剰余を取る。
    RectangleIntersectionAreaSum<__int128_t> rects;
    while (n--) {
        long l, d, r, u, w;
        std::cin >> l >> d >> r >> u >> w;
        rects.add_rect(l, r, d, u, w);
    }
    while (q--) {
        long l, d, r, u;
        std::cin >> l >> d >> r >> u;
        rects.add_query(l, r, d, u);
    }
    for (auto sum : rects.solve()) std::cout << long(sum % 998244353) << '\n';
}
