#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <vector>
#include "math/modular/crt_mod.hpp"

int main() {
    auto check = [](const std::vector<long>& r, const std::vector<long>& m, long mod, long x, long p, bool large = false) {
        auto [residue, period, overflow] = crt_mod(r, m, mod);
        assert(residue == x && period == p && overflow == large);
    };
    check({}, {}, 1, 0, 0);
    check({}, {}, 8, 0, 1);
    check({LONG_MIN, LONG_MAX}, {1, 1}, 6, 0, 1);
    check({LONG_MIN}, {LONG_MAX}, LONG_MAX, LONG_MAX - 1, 0);
    check({2, 4}, {6, 8}, 10, 0, 4);
    check({4, 4, 4}, {4, 6, 12}, 6, 4, 0);
    check({0, 1}, {2, 4}, 1, -1, 0);
    check({-1, -1}, {LONG_MAX, 2}, LONG_MAX, LONG_MAX - 1, 0, true);
    // 途中で周期が long を超えた後でも、後続の矛盾を見落とさない。
    check({0, 0, 1}, {LONG_MAX, 2, 2}, 97, -1, 0);
    check({LONG_MAX - 1, LONG_MIN}, {LONG_MAX, 2}, 2, 0, 0, true);

    std::mt19937 rng(123);
    for (int t = 0; t < 20000; ++t) {
        int n = rng() % 6;
        std::vector<long> r(n), m(n);
        long period = 1, mod = 1 + rng() % 60;
        for (int i = 0; i < n; ++i) {
            m[i] = 1 + rng() % 10;
            r[i] = int(rng() % 101) - 50;
            period = std::lcm(period, m[i]);
        }
        // 1 周期を直接探索する。
        long x = 0;
        for (; x < period; ++x) {
            int j = 0;
            while (j < n && (x - r[j]) % m[j] == 0) ++j;
            if (j == n) break;
        }
        if (x == period)
            check(r, m, mod, -1, 0);
        else
            check(r, m, mod, x % mod, period % mod);
    }

    // 304 bit の周期 P と x = floor(P/7993) + 29398123987231 から作った各剰余。
    std::vector<long> m{LONG_MAX, 1L << 62, 4052555153018976267L, 1490116119384765625L, 3909821048582988049L};
    std::vector<long> r{-3837945754456894082L, -72668267123335536L, -1206661614535235028L, -729089098424720183L, -216666551397126707L};
    for (int t = 0; t < 5; ++t) {
        check(r, m, 998244353, 952869755, 566312285, true);
        check(r, m, LONG_MAX, 5385426282397881725L, 0, true);
        std::rotate(r.begin(), r.begin() + 1, r.end());
        std::rotate(m.begin(), m.begin() + 1, m.end());
    }
}
