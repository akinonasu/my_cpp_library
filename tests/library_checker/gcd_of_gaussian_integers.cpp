#include "math/gaussian_gcd.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    while (q--) {
        long a, b, c, d;
        std::cin >> a >> b >> c >> d;
        auto [x, y] = gaussian_gcd({a, b}, {c, d});
        std::cout << x << ' ' << y << '\n';
    }
}
