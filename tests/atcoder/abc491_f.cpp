#include "math/floor_linear_fraction.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        long a, b, c, d, l, r;
        std::cin >> a >> b >> c >> d >> l >> r;
        // 問題は閉区間 [l,r] なので、半開区間 [l,r+1) に直す。
        std::cout << count_distinct_floor_fraction(a, b, c, d, l, r + 1) << '\n';
    }
}
