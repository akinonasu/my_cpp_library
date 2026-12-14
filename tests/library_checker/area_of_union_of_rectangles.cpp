#include "algorithm/plane_sweap.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    RectangleUnion<long> rects;
    while (n--) {
        long l, d, r, u;
        std::cin >> l >> d >> r >> u;
        // 境界は面積に影響しないので、右端・上端はそのまま半開区間の終点にする。
        rects.add_rect(l, r, d, u);
    }
    std::cout << rects.area() << '\n';
}
