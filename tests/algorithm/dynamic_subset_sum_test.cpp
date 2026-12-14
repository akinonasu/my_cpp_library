#include "algorithm/dp/dynamic_subset_sum.hpp"

#include "math/modular/modint.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <vector>

int main() {
    DynamicSubsetSum<long> zero(0);
    zero.add(1);
    zero.erase(1);
    assert(zero.count(0) == 1);

    DynamicSubsetSum<long> dp(4);
    dp.add(2);
    dp.add(2);
    dp.add(std::numeric_limits<long>::max());
    assert(dp.count(2) == 2 && dp.count(4) == 1);
    dp.erase(2);
    dp.erase(std::numeric_limits<long>::max());
    assert(dp.count(2) == 1 && dp.count(4) == 0);
    dp.dump();

    // 同じ値を複数含む小さい集合で、全ての部分集合を直接数える。
    std::mt19937 rng(321);
    for (int it = 0; it < 200; ++it) {
        int limit = rng() % 25;
        DynamicSubsetSum<long> exact(limit);
        DynamicSubsetSum<StaticModInt<6>> mod(limit);
        std::vector<int> a;
        for (int i = 0; i < 80; ++i) {
            if (a.empty() || (a.size() < 9 && rng() % 2)) {
                int x = 1 + rng() % 8;
                a.push_back(x);
                exact.add(x);
                mod.add(x);
            } else {
                int j = rng() % a.size();
                exact.erase(a[j]);
                mod.erase(a[j]);
                a.erase(a.begin() + j);
            }
            std::vector<int> expected(limit + 1);
            int n = int(a.size());
            for (int mask = 0; mask < (1 << n); ++mask) {
                int s = 0;
                for (int j = 0; j < n; ++j) {
                    if (mask >> j & 1) s += a[j];
                }
                if (s <= limit) ++expected[s];
            }
            for (int s = 0; s <= limit; ++s) {
                assert(exact.count(s) == expected[s]);
                assert(mod.count(s) == StaticModInt<6>(expected[s]));
            }
        }
    }
}
