#include "algorithm/interval_assignment.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <limits>
#include <random>
#include <set>
#include <utility>
#include <vector>

using Intervals = std::vector<std::pair<long, long>>;

void check(const Intervals& a, int expected) {
    auto [count, assigned] = interval_assignment(a);
    assert(count == expected && assigned.size() == a.size());
    std::set<long> used;
    for (int i = 0; i < int(a.size()); ++i) {
        auto [ok, x] = assigned[i];
        if (ok) {
            assert(a[i].first <= x && x < a[i].second);
            assert(used.insert(x).second);
        } else {
            assert(x == 0);
        }
    }
    assert(int(used.size()) == count);
}

// [-3, 4) の 7 個の整数について、使用済み集合をすべて試す。
int brute(const Intervals& a) {
    std::vector<bool> possible(128);
    possible[0] = true;
    int ans = 0;
    for (auto [l, r] : a) {
        for (int mask = 127; mask >= 0; --mask) {
            if (!possible[mask]) continue;
            for (long x = l; x < r; ++x) {
                int bit = 1 << (x + 3);
                if (mask & bit) continue;
                possible[mask | bit] = true;
                ans = std::max(ans, std::popcount(unsigned(mask)) + 1);
            }
        }
    }
    return ans;
}

int main() {
    check({}, 0);
    check({{0, 0}, {-1, -1}}, 0);
    check({{-1, 0}, {-1, 0}, {-1, 1}}, 2);
    check({{0, 4}, {0, 1}, {1, 2}, {2, 3}}, 4);
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    check({{lo, hi}, {lo, lo + 1}, {hi - 1, hi}, {hi - 1, hi}, {hi, hi}}, 3);

    std::mt19937 rng(325);
    for (int it = 0; it < 3000; ++it) {
        Intervals a(rng() % 13);
        for (auto& [l, r] : a) {
            l = int(rng() % 8) - 3;
            r = int(rng() % 8) - 3;
            if (l > r) std::swap(l, r);
        }
        check(a, brute(a));
    }
}
