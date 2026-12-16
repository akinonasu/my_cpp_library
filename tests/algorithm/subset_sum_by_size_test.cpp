#include "algorithm/subset_sum_by_size.hpp"

#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

void check(const std::vector<long>& a, __int128_t limit) {
    int n = int(a.size());
    auto actual = subset_sum_less_by_size(a, limit);
    assert(int(actual.size()) == n + 1);
    std::vector<long> count(n + 1);
    std::vector<__int128_t> sum(n + 1);
    for (unsigned mask = 0; mask < (1U << n); ++mask) {
        __int128_t s = 0;
        for (int i = 0; i < n; ++i) {
            if (mask >> i & 1U) s += a[i];
        }
        if (s >= limit) continue;
        int k = std::popcount(mask);
        ++count[k];
        sum[k] += s;
    }
    for (int k = 0; k <= n; ++k) {
        assert(actual[k].count == count[k]);
        assert(actual[k].sum == sum[k]);
    }
}

int main() {
    check({}, 0);
    check({}, 1);
    check({-3}, -3);
    check({0, 0, 0, 0}, 1);
    check({-4, -4, 1, 2, 2}, -2);

    // 片側だけで long の範囲を超える場合と、両側で打ち消す場合を含む。
    constexpr long lo = std::numeric_limits<long>::min();
    constexpr long hi = std::numeric_limits<long>::max();
    for (auto limit : std::vector<__int128_t>{__int128_t(lo) - 1, lo, -1, 0, hi, __int128_t(hi) + 1}) {
        check({lo, lo, hi, hi, 0}, limit);
    }

    std::mt19937 rng(464);
    for (int it = 0; it < 400; ++it) {
        std::vector<long> a(rng() % 13);
        for (long& x : a) x = int(rng() % 13) - 6;
        check(a, int(rng() % 41) - 20);
    }

    // 20 個選ぶ場合は個数が 32 bit、和の合計が 64 bit を超える。
    auto stats = subset_sum_less_by_size(std::vector<long>(40, hi), __int128_t(hi) * 20 + 1);
    assert(stats[20].count == 137846528820L);
    assert(stats[20].sum == __int128_t(hi) * 20 * stats[20].count);
    assert(stats[21].count == 0 && stats[21].sum == 0);
}
