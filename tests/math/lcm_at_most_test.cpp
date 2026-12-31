#include "math/lcm_at_most.hpp"

#include <cassert>
#include <climits>
#include <cstdint>
#include <initializer_list>
#include <numeric>
#include <random>

int main() {
    for (long a = 0; a <= 32; ++a) {
        for (long b = 0; b <= 32; ++b) {
            long l = 0;
            if (a != 0 && b != 0) {
                l = 1;
                while (l % a != 0 || l % b != 0) ++l;
            }
            for (long limit = 0; limit <= 100; ++limit)
                assert(lcm_at_most(a, b, limit) == (l <= limit ? l : -1));
        }
    }
    auto check = [](long a, long b, long limit) {
        __int128_t l = a == 0 || b == 0 ? 0 : __int128_t(a) * b / std::gcd(a, b);
        long want = l <= limit ? long(l) : -1;
        assert(lcm_at_most(a, b, limit) == want);
        assert(lcm_at_most(b, a, limit) == want);
    };
    for (long a : {0L, 1L, 2L, 3L, 1L << 32, LONG_MAX / 2, LONG_MAX / 2 + 1, LONG_MAX - 1, LONG_MAX}) {
        for (long b : {0L, 1L, 2L, 3L, 1L << 32, LONG_MAX / 2, LONG_MAX / 2 + 1, LONG_MAX - 1, LONG_MAX}) {
            check(a, b, 0);
            check(a, b, LONG_MAX);
            __int128_t l = a == 0 || b == 0 ? 0 : __int128_t(a) * b / std::gcd(a, b);
            if (l <= LONG_MAX) {
                check(a, b, long(l));
                if (l > 0) check(a, b, long(l) - 1);
                if (l < LONG_MAX) check(a, b, long(l) + 1);
            }
        }
    }
    std::mt19937_64 rng(4902026);
    for (int t = 0; t < 100'000; ++t) {
        long a = long(rng() & LONG_MAX), b = long(rng() & LONG_MAX);
        if (t % 3 == 1) b = a;
        if (t % 3 == 2) {
            a %= 1'000'000'000L;
            b %= 1'000'000'000L;
        }
        check(a, b, long(rng() & LONG_MAX));
    }
}
