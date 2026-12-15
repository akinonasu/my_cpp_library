#include "math/fixed_discrete_log.hpp"

#include <cassert>
#include <climits>
#include <vector>

int main() {
    // 小さい素数の全原始根について、順に累乗して得た最小指数と照合する。
    for (int p = 2; p <= 181; ++p) {
        bool prime = true;
        for (int q = 2; q * q <= p; ++q)
            if (p % q == 0) prime = false;
        if (!prime) continue;
        for (int g = 1; g < p; ++g) {
            std::vector<int> first(p, -1);
            int n = 0;
            for (int a = 1; first[a] == -1; a = a * g % p) first[a] = n++;
            if (n != p - 1) continue;
            FixedDiscreteLog log_g(g, p);
            for (int a = 0; a < p; ++a) {
                assert(log_g.get(a) == first[a]);
                assert(log_g.get(a - p) == first[a]);
                assert(log_g.get(a + p) == first[a]);
            }
        }
    }

    FixedDiscreteLog log_g(3, 17);
    log_g.dump();
    assert(log_g.get(0) == -1);
    assert(log_g.get(-1) == 8);
    assert(log_g.get(LONG_MIN) == 10); // いずれも 8 ≡ 3^10 (mod 17)。
    assert(log_g.get(LONG_MAX) == 10);

    // 32 bit 上限に近い法で、√p の境界と大きい指数を確認する。
    constexpr int p = INT_MAX;
    FixedDiscreteLog large(7, p);
    for (int a : {46339, 46340, 46341, 46342, p / 2, p - 1}) {
        int x = large.get(a);
        assert(0 <= x && x < p - 1);
        assert(prime::pow_mod(7, x, p) == a);
    }
    for (int x : {0, 1, 2, p / 2, p - 3, p - 2}) {
        assert(large.get(prime::pow_mod(7, x, p)) == x);
    }
}
