#include "math/stirling_first_kind_small_prime.hpp"

#include <cassert>
#include <limits>
#include <vector>

int main() {
    for (int p = 2; p <= 101; ++p) {
        bool prime = true;
        for (int d = 2; d * d <= p; ++d)
            if (p % d == 0) prime = false;
        if (!prime) continue;
        const StirlingFirstKindSmallPrime s(p);

        // p をまたいでも愚直に x - (n - 1) を掛け、全係数を照合する。
        constexpr int limit = 512;
        std::vector<int> row(limit + 1);
        row[0] = 1;
        for (int n = 0; n <= limit; ++n) {
            for (int k = n; k > 0; --k) {
                int v = row[k - 1] - (n - 1) * row[k];
                row[k] = (v % p + p) % p;
            }
            if (n > 0) row[0] = 0;
            for (int k = 0; k <= n; ++k) assert(s.get(n, k) == row[k]);
            assert(s.get(n, -1) == 0);
            assert(s.get(n, n + 1) == 0);
        }

        // n が p の正の冪なら下降階乗は x^n - x^(n/p)。
        constexpr long max_n = std::numeric_limits<long>::max();
        long power = p;
        while (power <= max_n / p) power *= p;
        assert(s.get(power, power / p) == p - 1);
        assert(s.get(power, power / p + 1) == 0);
        for (long n : {1'000'000'000'000'000'000L, max_n}) {
            long pairs = long(__int128_t(n) * (n - 1) / 2 % p);
            assert(s.get(n, n - 1) == (p - pairs) % p);
            assert(s.get(n, n) == 1);
            assert(s.get(n, 0) == 0);
        }
    }

    const StirlingFirstKindSmallPrime s(5);
    assert(s.get(3, 2) == 2); // -3 mod 5
    assert(s.get(9, 1) == 0);
    assert(s.get(9, 5) == 4); // 余りが 0 でも長さ 4 の下降階乗の最高次項が効く。
    s.dump();
}
