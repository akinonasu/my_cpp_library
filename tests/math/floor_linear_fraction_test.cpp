#include "math/floor_linear_fraction.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <set>

using Wide = __int128_t;

// 小区間の整数点を全列挙する独立オラクル。分母0なら -1（テスト対象外）。
long brute(long a, long b, long c, long d, long l, long r) {
    std::set<Wide> seen;
    for (Wide k = l; k < r; ++k) {
        Wide p = Wide(a) * k + b, q = Wide(c) * k + d;
        if (q == 0) return -1;
        Wide f = p / q;
        if (p % q != 0 && ((p < 0) != (q < 0))) --f;
        seen.insert(f);
    }
    return long(seen.size());
}

int main() {
    constexpr long mn = std::numeric_limits<long>::min();
    constexpr long mx = std::numeric_limits<long>::max();
    using Case = std::array<long, 7>;
    const Case cases[]{
        {0, 0, 0, 0, 3, 3, 0},
        {1, 0, 1, 1, 0, 1, 1},
        {1, 0, 0, 2, -1, 1, 2},
        {-1, 0, 0, -2, -1, 1, 2},
        {0, 10, 1, 0, 1, 11, 5},
        {2, 12, 3, 1, 1, 5, 3},
        {87, 23, 1, 42, 12, 84, 38},
        {987654321, 123456789, 1, 345678901, 123456789, 876543211, 420135964},
        {1, 0, 2, 1, -2, 1, 2},
        {0, 2, 2, 1, -1, 2, 3},
        {2, 1, 2, 1, -100, 100, 1},
        {5, 0, 10, 1, -2, 3, 1},
        {0, 6, 1, 1, 1, 5, 3},
        {0, 6, -1, 5, 1, 5, 4},
        {0, 6, 1, -5, 1, 5, 3},
        {0, 1, 1, -2, 0, 2, 1}, // r の極は区間外。
        {0, 1, 1, -2, 2, 2, 0},
        {1, 0, 0, 3, mn, mx, 6148914691236517206L},
        {1, 0, 0, 2, mn, mx - 1, mx},
        {0, -1, 0, mn, mn, mx, 1},
        {0, 1, 2, 1, mn, mx, 3},
        {1, 0, 2, 1, mn, mx, 2},
        {2, 1, 2, 1, mn, mx, 1},
        {1, 0, 0, mn, mn, mx, 3},
        {1, 0, -2, 1, mn, mx, 2},
        {0, 1, 3, mn, 3074457345618258600L, 3074457345618258606L, 3},
        {1, 0, mn, 1, -2, 3, 2},
        {mn, mn, mx, mn, -1, 3, 4},
        {mx, mn, mn, mn, 0, 3, 3},
        {1, 0, mx, 1, mx - 10, mx, 1},
    };
    for (auto [a, b, c, d, l, r, answer] : cases) {
        assert(count_distinct_floor_fraction(a, b, c, d, l, r) == answer);
    }

    long checked = 0;
    auto check = [&](long a, long b, long c, long d, long l, long r) {
        long answer = brute(a, b, c, d, l, r);
        if (answer == -1) return;
        assert(count_distinct_floor_fraction(a, b, c, d, l, r) == answer);
        ++checked;
    };
    for (long a = -4; a <= 4; ++a)
        for (long b = -4; b <= 4; ++b)
            for (long c = -4; c <= 4; ++c)
                for (long d = -4; d <= 4; ++d)
                    for (long l = -4; l <= 4; ++l)
                        for (long r = l; r <= 5; ++r) check(a, b, c, d, l, r);

    std::mt19937_64 rng(491);
    const std::array<long, 11> special{mn, mn + 1, -100, -2, -1, 0, 1, 2, 100, mx - 1, mx};
    auto random_long = [&] {
        if (rng() & 1) return special[rng() % special.size()];
        return std::bit_cast<long>(std::uint64_t(rng()));
    };
    for (int t = 0; t < 50000; ++t) {
        long l = random_long();
        long r = long(std::min(Wide(mx), Wide(l) + rng() % 16));
        long a = random_long(), b = random_long(), c = random_long(), d = random_long();
        check(a, b, c, d, l, r);
    }
    std::cout << checked << " exhaustive/random cases OK\n";
}
