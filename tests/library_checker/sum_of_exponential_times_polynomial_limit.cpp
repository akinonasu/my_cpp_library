#include "math/modint.hpp"
#include "math/polynomial/exponential_power_sum.hpp"

#include <iostream>

int main() {
    mint r;
    int d;
    std::cin >> r >> d;
    std::cout << exponential_power_sum_limit(r, d) << '\n';
}
