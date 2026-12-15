#include "math/fast_prime_sieve.hpp"
#include "math/kth_root_integer.hpp"

#include <iostream>

int main() {
    long l, r;
    std::cin >> l >> r;

    // 最小公倍数が変わるのは素数べきのときだけ。初項の 1 種類に、l < p^k <= r の個数を足す。
    long ans = 1;
    for (int k = 1; (1L << k) <= r; ++k) {
        long lo = kth_root_integer(l, k);
        long hi = kth_root_integer(r, k);
        // lo < p <= hi を区間篩の半開区間に直す。
        ans += count_primes(lo + 1, hi + 1);
    }
    std::cout << ans << '\n';
}
