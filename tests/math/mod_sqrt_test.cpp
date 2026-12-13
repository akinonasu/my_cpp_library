#include "math/modular/mod_sqrt.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <initializer_list>
#include <random>
#include <vector>

int main() {
    for (int p = 2; p <= 521; ++p) {
        bool prime = true;
        for (int d = 2; d * d <= p; ++d)
            if (p % d == 0) prime = false;
        if (!prime) continue;
        std::vector<int> want(p, -1);
        for (int x = p - 1; x >= 0; --x) want[x * x % p] = x;
        for (int a = 0; a < p; ++a) {
            assert(mod_sqrt(a, p) == want[a]);
            assert(mod_sqrt(a - p, p) == want[a]);
        }
        for (long a : {LONG_MIN, LONG_MAX})
            assert(mod_sqrt(a, p) == want[(a % p + p) % p]);
    }

    std::mt19937_64 rng(20261213);
    // 29 × 2^57 + 1 は p-1 が大きな 2 冪を含む素数。最後の素数は LONG_MAX に近い。
    for (long p : {998244353L, (1L << 61) - 1, 29L * (1L << 57) + 1, LONG_MAX - 24}) {
        assert(mod_sqrt(0, p) == 0 && mod_sqrt(-p, p) == 0);
        assert(mod_sqrt(1, p) == 1 && mod_sqrt(p - 1, p) == mod_sqrt(-1, p));
        if (p % 4 == 3) assert(mod_sqrt(-1, p) == -1);
        for (int i = 0; i < 500; ++i) {
            long x = long(rng() % p);
            long a = long(__int128_t(x) * x % p);
            assert(mod_sqrt(a, p) == std::min(x, p - x));
            assert(mod_sqrt(a - p, p) == std::min(x, p - x));
        }
    }
}
