#include "math/modint.hpp"
#include "math/polynomial/exponential_power_sum.hpp"

#include <iostream>

int main() {
    mint r;
    int d;
    long n;
    std::cin >> r >> d >> n;
    std::cout << exponential_power_sum(r, d, n) << '\n';
}
