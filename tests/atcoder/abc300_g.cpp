#include "math/count_smooth_numbers.hpp"

#include <iostream>

int main() {
    long n;
    int p;
    std::cin >> n >> p;
    std::cout << count_smooth_numbers(n, p) << '\n';
}
