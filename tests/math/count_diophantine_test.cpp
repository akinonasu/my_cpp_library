#include "math/integer/count_diophantine.hpp"

#include <array>
#include <cassert>
#include <climits>
#include <random>

int main() {
    using Wide = __int128_t;
    auto check = [](long a, long b, long c, long l, long r, long s, long t) {
        int ans = 0;
        for (long x = l; x < r; ++x)
            for (long y = s; y < t; ++y) ans += Wide(c) - Wide(a) * x == Wide(b) * y;
        assert(count_diophantine(a, b, c, l, r, s, t) == __uint128_t(ans));
    };
    for (int a = -5; a <= 5; ++a)
        for (int b = -5; b <= 5; ++b)
            for (int c = -12; c <= 12; ++c) check(a, b, c, -6, 5, -4, 9);

    std::mt19937 rng(3581);
    auto pick = [&] { return int(rng() % 51) - 25; };
    for (int i = 0; i < 20000; ++i) {
        int l = pick(), s = pick();
        check(pick(), pick(), pick(), l, l + rng() % 15, s, s + rng() % 15);
    }

    constexpr long lo = LONG_MIN, hi = LONG_MAX;
    std::array<long, 7> coeff{lo, lo + 1, hi, -13, -1, 0, 1};
    std::array<long, 3> starts{lo, -4, hi - 8};
    for (long a : coeff)
        for (long b : coeff)
            for (long c : coeff)
                for (long l : starts)
                    for (long s : starts) check(a, b, c, l, l + 8, s, s + 8);

    __uint128_t width = (__uint128_t(1) << 64) - 1;
    auto all = [](long a, long b, long c) { return count_diophantine(a, b, c, lo, hi, lo, hi); };
    assert(all(0, 0, 0) == width * width);
    assert(all(0, 0, hi) == 0);
    assert(all(-1, 0, lo) == 0);
    assert(all(0, 1, lo) == width);
    assert(all(1, -1, 0) == width);
    assert(all(lo, lo, 0) == width - 2);
    assert(all(lo, lo, lo) == width - 3);
    assert(all(lo, hi, 0) == 2);
}
