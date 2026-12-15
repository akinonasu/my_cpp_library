#include "utility/util.hpp"

#include <iostream>

int main() {
    long a, m, l, r;
    std::cin >> a >> m >> l >> r;

    // l <= a + k*m <= r を満たす整数 k を数える。負の商も左端は切り上げ、右端は切り捨てる。
    long first = div_ceil(l - a, m);
    long last = div_floor(r - a, m);
    std::cout << last - first + 1 << '\n';
}
