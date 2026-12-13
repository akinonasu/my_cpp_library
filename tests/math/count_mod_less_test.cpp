#include "math/integer/count_mod_less.hpp"
#include <cassert>
#include <climits>
#include <cstdint>
#include <random>

int main() {
    auto check = [](long n, long m, long a, long b, long x) {
        long want = 0;
        for (long i = 0; i < n; ++i) {
            long r = long((__int128_t(a) * i + b) % m);
            if (r < 0) r += m;
            want += r < x;
        }
        assert(count_mod_less(n, m, a, b, x) == want);
    };
    for (int m = 1; m <= 12; ++m)
        for (int n = 0; n <= 12; ++n)
            for (int a = -m; a <= m; ++a)
                for (int b = -m; b <= m; ++b)
                    for (int x = -1; x <= m + 1; ++x) check(n, m, a, b, x);

    std::mt19937_64 rng(137);
    for (int t = 0; t < 10000; ++t) {
        long m = 1 + long(rng() % LONG_MAX);
        long a = long(rng()), b = long(rng()), x = long(rng() % m);
        check(long(rng() % 100), m, a, b, x);
    }
    check(100, LONG_MAX, LONG_MIN, LONG_MIN, LONG_MAX - 50);
    check(100, LONG_MAX, LONG_MAX, LONG_MIN, LONG_MIN);

    // 累積和が long を超える場合。公差が法と互いに素なら 1 周で全剰余が 1 回ずつ出る。
    constexpr long n = LONG_MAX;
    assert(count_mod_less(n, n, LONG_MIN, LONG_MIN, n - 1) == n - 1);
    assert(count_mod_less(n, n, n - 2, 0, n / 2) == n / 2);
    assert(count_mod_less(n, n, n / 2, n - 1, 1) == 1);
    assert(count_mod_less(n, 2, -1, 0, 1) == n / 2 + 1);
    assert(count_mod_less(n, n, 0, 0, 1) == n);
    assert(count_mod_less(n, n, 0, -1, n - 1) == 0);
    assert(count_mod_less(n, n, -1, 1, LONG_MAX) == n);
}
