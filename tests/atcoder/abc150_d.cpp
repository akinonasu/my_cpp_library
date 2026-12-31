#include "math/lcm_at_most.hpp"

#include <iostream>
#include <vector>

int main() {
    int n;
    long m;
    std::cin >> n >> m;
    std::vector<long> a(n);
    long l = 1;
    for (long& x : a) {
        std::cin >> x;
        x /= 2;
        l = lcm_at_most(l, x, m);
        if (l == -1) {
            std::cout << 0 << '\n';
            return 0;
        }
    }
    // X は l の倍数であり、すべての x について X/x が奇数でなければならない。
    for (long x : a) {
        if ((l / x) % 2 == 0) {
            std::cout << 0 << '\n';
            return 0;
        }
    }
    std::cout << (m / l + 1) / 2 << '\n';
}
