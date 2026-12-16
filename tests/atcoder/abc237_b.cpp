#include "grid_graph/grid_base.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w;
    std::cin >> h >> w;
    Grid<int> a(h, w);
    for (int r = 0; r < h; ++r) {
        for (int& x : a[r]) std::cin >> x;
    }

    // 転置後の高さと幅は、それぞれ元の幅と高さになる。
    auto b = a.transpose();
    for (int r = 0; r < b.h(); ++r) {
        for (int c = 0; c < b.w(); ++c) {
            if (c) std::cout << ' ';
            std::cout << b(r, c);
        }
        std::cout << '\n';
    }
}
