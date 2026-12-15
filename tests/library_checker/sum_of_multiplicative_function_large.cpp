#include "math/sum_of_multiplicative_function_large.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using Mint = StaticModInt<469762049>;
    int t;
    std::cin >> t;
    while (t--) {
        long n;
        Mint a, b;
        std::cin >> n >> a >> b;
        auto prime_power = [&](int p, int e) { return a * e + b * p; };
        std::cout << sum_of_multiplicative_function_large(n, a, b, prime_power) << '\n';
    }
}
