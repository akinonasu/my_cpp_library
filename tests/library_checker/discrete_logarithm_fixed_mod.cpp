#include "math/fixed_discrete_log.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int p, g, n;
    std::cin >> p >> g >> n;
    FixedDiscreteLog log_g(g, p);
    while (n--) {
        int a;
        std::cin >> a;
        std::cout << log_g.get(a) << '\n';
    }
}
