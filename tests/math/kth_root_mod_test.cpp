#include "math/kth_root_mod.hpp"

#include <cassert>
#include <climits>
#include <initializer_list>
#include <vector>

long power(long x, long k, int p) {
    long y = 1;
    while (k > 0) {
        if (k & 1) y = y * x % p;
        x = x * x % p;
        k >>= 1;
    }
    return y;
}

int main() {
    // 0^0 = 1 を含め、全探索で解の有無を求める。解が複数ならどれでもよい。
    for (int p = 2; p <= 101; ++p) {
        bool prime = true;
        for (int i = 2; i * i <= p; ++i)
            if (p % i == 0) prime = false;
        if (!prime) continue;
        for (int k = 0; k <= 2 * p; ++k) {
            std::vector<bool> exists(p);
            for (int x = 0; x < p; ++x) exists[power(x, k, p)] = true;
            for (int y = 0; y < p; ++y) {
                int x = kth_root_mod(k, y, p);
                if (exists[y]) {
                    assert(0 <= x && x < p && power(x, k, p) == y);
                } else {
                    assert(x == -1);
                }
                assert(kth_root_mod(k, y - p, p) == x);
            }
        }
    }

    // p-1 が 2 冪、複数の素数の平方で割れる場合、4 × 15737² の場合など。
    for (int p : {65537, 754974721, 990612677, 998244353, 999999937, INT_MAX}) {
        for (long k : {2L, 3L, 6L, 12L, 15737L, 1L << 20, 1000000000L, LONG_MAX}) {
            for (long a : {2, 3, 1234, p / 2, p - 1}) {
                long y = power(a, k, p);
                int x = kth_root_mod(k, y, p);
                assert(0 <= x && x < p && power(x, k, p) == y);
            }
        }
        assert(kth_root_mod(p - 1, 2, p) == -1);
        assert(kth_root_mod(1, LONG_MIN, p) == (LONG_MIN % p + p) % p);
    }
    int x = kth_root_mod(15737, 280014828, 990612677);
    assert(x >= 0 && power(x, 15737, 990612677) == 280014828);
}
