#include "algorithm/plane_sweap.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    std::cin >> n >> m >> q;
    RectangleIntersectionAreaSum<long> black;
    // 各行の黒い部分を高さ 1 の矩形として登録する。行・列ともに 0 始まりの半開区間に直す。
    for (int i = 0; i < n; ++i) {
        int l, r;
        std::cin >> l >> r;
        black.add_rect(i, i + 1, l - 1, r);
    }
    while (q--) {
        int a, b, c, d;
        std::cin >> a >> b >> c >> d;
        black.add_query(a - 1, b, c - 1, d);
    }
    // 行同士は重ならないので、窓との共通面積の総和がそのまま黒マス数になる。
    for (long count : black.solve()) std::cout << count << '\n';
}
