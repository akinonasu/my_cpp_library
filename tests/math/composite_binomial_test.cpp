#include "math/combinatorics/composite_binomial.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <vector>

int main() {
    for (int m = 1; m <= 256; ++m) {
        CompositeBinomial comb(m);
        assert(comb.mod() == m);
        std::vector<int> row(81);
        row[0] = 1 % m;
        for (int n = 0; n <= 80; ++n) {
            for (int k = 0; k <= n; ++k) assert(comb.C(n, k) == row[k]);
            assert(comb.C(n, -1) == 0 && comb.C(n, n + 1) == 0);
            if (n < 80)
                for (int k = n + 1; k > 0; --k) row[k] = (row[k] + row[k - 1]) % m;
        }
    }

    std::mt19937_64 rng(5238);
    for (int m : {1, 72, 97, 243, 360, 1 << 20, 1'000'000'008, 2'147'395'600, INT_MAX - 1}) {
        CompositeBinomial comb(m);
        assert(comb.C(LONG_MIN, 0) == 0);
        assert(comb.C(LONG_MAX, LONG_MIN) == 0);
        assert(comb.C(LONG_MAX, 1) == LONG_MAX % m);
        assert(comb.C(LONG_MAX, LONG_MAX) == 1 % m);
        for (int i = 0; i < 1000; ++i) {
            long n = 2 + long(rng() % (LONG_MAX - 1)), k = 1 + long(rng() % (n - 1));
            assert(comb.C(n, 2) == __int128_t(n) * (n - 1) / 2 % m);
            assert(comb.C(n, k) == comb.C(n, n - k));
            assert(comb.C(n, k) == (long(comb.C(n - 1, k - 1)) + comb.C(n - 1, k)) % m);
        }
    }

    CompositeBinomial large(1'000'000'008);
    // 多倍長整数で二項係数を直接求めた値。
    assert(large.C(1'000'000'000'000'000'000L, 37) == 813332016);
    assert(large.C(LONG_MAX, 100) == 931521521);
    assert(CompositeBinomial(INT_MAX - 1).C(LONG_MAX, 100) == 564335471);
    CompositeBinomial(72).dump();
}
