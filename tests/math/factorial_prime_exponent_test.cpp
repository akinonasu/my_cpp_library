#include "math/prime.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <random>

// 128bit で素数べきそのものを列挙し、各べきの倍数の個数を足す別実装。
void check(long n, long p) {
    long expected = 0;
    for (__int128_t q = p; q <= n; q *= p) expected += long(n / q);
    assert(prime::factorial_prime_exponent(n, p) == expected);
}

int main() {
    // 試し割りで検出した小さい全素数に対し、各整数に含まれる p を逐次足す。
    for (int p = 2; p <= 257; ++p) {
        bool is_prime = true;
        for (int d = 2; d * d <= p; ++d)
            if (p % d == 0) is_prime = false;
        if (!is_prime) continue;
        long expected = 0;
        for (int n = 0; n <= 4096; ++n) {
            if (n > 0)
                for (int x = n; x % p == 0; x /= p) ++expected;
            assert(prime::factorial_prime_exponent(n, p) == expected);
        }
    }

    constexpr long lim = std::numeric_limits<long>::max();
    std::mt19937_64 rng(20261231);
    for (long p : {2L, 3L, 5L, 7L, 257L, 65'537L, 999'983L, 4'294'967'291L, (1L << 61) - 1}) {
        check(0, p);
        check(1, p);
        check(lim, p);
        check(lim - 1, p);
        for (__int128_t q = p; q <= lim; q *= p) {
            check(long(q - 1), p);
            check(long(q), p);
            if (q < lim) check(long(q + 1), p);
        }
        for (int t = 0; t < 2000; ++t) check(long(rng() & static_cast<unsigned long>(lim)), p);
    }
    assert(prime::factorial_prime_exponent(lim, 2) == lim - 63);
    assert(prime::factorial_prime_exponent(500'000'000'000'000'000L, 5) == 124'999'999'999'999'995L);
}
