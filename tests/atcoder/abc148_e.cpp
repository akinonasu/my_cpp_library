#include "math/prime.hpp"

#include <iostream>

int main() {
    long n;
    std::cin >> n;
    // 奇数なら 2 がない。偶数なら 2^(n/2) * (n/2)! なので、5 の指数が答え。
    std::cout << (n % 2 ? 0 : prime::factorial_prime_exponent(n / 2, 5)) << '\n';
}
