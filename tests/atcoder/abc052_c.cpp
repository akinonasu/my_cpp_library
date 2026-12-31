#include "math/modint.hpp"
#include "math/prime.hpp"

#include <iostream>

int main() {
    int n;
    std::cin >> n;
    PrimeSieve sieve(n);
    mint1000000007 ans = 1;
    for (int p : sieve.primes()) ans *= prime::factorial_prime_exponent(n, p) + 1;
    std::cout << ans << '\n';
}
