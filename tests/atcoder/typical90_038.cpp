#include "math/lcm_at_most.hpp"

#include <iostream>

int main() {
    long a, b;
    std::cin >> a >> b;
    long l = lcm_at_most(a, b, 1'000'000'000'000'000'000L);
    if (l == -1) std::cout << "Large\n";
    else std::cout << l << '\n';
}
