#include "math/prime.hpp"

#include <cassert>
#include <limits>
#include <utility>
#include <vector>

void check(long l, long r) {
    std::vector<std::vector<std::pair<long, int>>> got(r - l);
    prime::factorize_range(l, r, [&](long x, long p, int e) {
        assert(l <= x && x < r);
        got[x - l].emplace_back(p, e);
    });

    // 各整数を独立に試し割りし、素因数の順序と指数をともに比べる。
    for (long x = l; x < r; ++x) {
        long v = x;
        std::vector<std::pair<long, int>> expected;
        for (long p = 2; p * p <= v; ++p) {
            int e = 0;
            while (v % p == 0) {
                v /= p;
                ++e;
            }
            if (e) expected.emplace_back(p, e);
        }
        if (v > 1) expected.emplace_back(v, 1);
        assert(got[x - l] == expected);
    }
}

int main() {
    check(1, 2);
    check(std::numeric_limits<long>::max(), std::numeric_limits<long>::max());
    for (int l = 1; l <= 100; ++l)
        for (int r = l; r <= 120; ++r) check(l, r);
    check(1, 10'001);

    // 高い素数べき、long が必要な残余素数、上端の直前が大きな素数の平方。
    check(1L << 39, (1L << 39) + 1);
    check(2 * 4'294'967'291L, 2 * 4'294'967'291L + 1);
    constexpr long square = 999'983L * 999'983;
    check(square - 10, square + 1);
    check(999'999'999'900L, 1'000'000'000'001L);
}
