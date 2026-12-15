#include "math/stirling_second_kind_small_prime.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <vector>

int main() {
    std::mt19937_64 rng(3623);
    for (int p : {2, 3, 5, 7, 11, 17, 31, 101, 4999}) {
        const StirlingSecondKindSmallPrime s(p);
        // p の倍数や p-1 ごとの周期の境界も含め、小さい範囲を漸化式で直接照合する。
        std::vector<int> row(321);
        row[0] = 1;
        for (int n = 0; n <= 320; ++n) {
            if (n > 0) {
                for (int k = n; k > 0; --k) row[k] = (row[k - 1] + k * row[k]) % p;
                row[0] = 0;
            }
            assert(s.get(n, -1) == 0 && s.get(n, n + 1) == 0);
            for (int k = 0; k <= n; ++k) assert(s.get(n, k) == row[k]);
        }

        for (long n : {1'000'000'000'000'000'000L, LONG_MAX}) {
            assert(s.get(n, 0) == 0 && s.get(n, 1) == 1);
            assert(s.get(n, n) == 1);
            assert(s.get(n, n - 1) == __int128_t(n) * (n - 1) / 2 % p);
            // k が p の倍数のとき、n-k が p-1 の倍数でなければ 0。
            long k = (n - p) / p * p;
            assert(s.get(k + p - 1, k) == k / p % p);
            if (p > 2) assert(s.get(k + 1, k) == 0);
        }
        for (int i = 0; i < 2000; ++i) {
            long n = 1 + long(rng() % LONG_MAX);
            long k = 1 + long(rng() % n);
            int x = s.get(n, k);
            assert(x == (s.get(n - 1, k - 1) + k % p * s.get(n - 1, k)) % p);
            if (p == 2) assert(x == (((n - k) & ((k - 1) / 2)) == 0));
        }
    }
    // p = 2 では (k-1)/2 と n-k の二進加算に繰り上がりがなければ奇数。
    const StirlingSecondKindSmallPrime parity(2);
    for (long k = 1; k <= 1000; ++k) {
        long n = (1L << 59) - 1 - (k - 1) / 2 + k;
        assert(parity.get(n, k) == 1);
        if (k >= 3) assert(parity.get(n + (k - 1) / 2, k) == 0);
    }
    StirlingSecondKindSmallPrime(3).dump();
}
