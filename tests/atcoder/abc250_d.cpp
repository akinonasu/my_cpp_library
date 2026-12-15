#include "math/fast_prime_sieve.hpp"
#include "math/kth_root_integer.hpp"

#include <algorithm>
#include <iostream>

int main() {
    long n;
    std::cin >> n;

    // p >= 2 なので q^3 <= n / 2。sieve の上端は含まれない。
    auto primes = sieve(kth_root_integer(n / 2, 3) + 1);
    long ans = 0;
    for (long q : primes) {
        // p < q かつ p * q^3 <= n。積を作らず、p の上限から個数を求める。
        long limit = std::min(q - 1, n / (q * q * q));
        ans += std::upper_bound(primes.begin(), primes.end(), limit) - primes.begin();
    }
    std::cout << ans << '\n';
}
