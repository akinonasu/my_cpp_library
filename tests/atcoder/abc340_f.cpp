#include "math/ext_gcd.hpp"

#include <iostream>

int main() {
    long x, y;
    std::cin >> x >> y;

    // 面積の 2 倍は |x*b - y*a|。まず -y*a + x*b = gcd(x, y) の解を求める。
    auto [g, a, b] = ext_gcd(-y, x);
    if (2 % g != 0) {
        std::cout << -1 << '\n';
        return 0;
    }
    std::cout << a * (2 / g) << ' ' << b * (2 / g) << '\n';
}
