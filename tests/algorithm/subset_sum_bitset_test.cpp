#include "algorithm/dp/subset_sum_bitset.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

template <class T>
void check(const std::vector<T>& a, int limit) {
    int n = int(a.size());
    std::vector<bool> expected(limit + 1);
    for (int mask = 0; mask < (1 << n); ++mask) {
        __int128_t sum = 0;
        for (int i = 0; i < n; ++i) {
            if (mask >> i & 1) sum += a[i];
        }
        if (sum <= limit) expected[int(sum)] = true;
    }
    auto got = subset_sum_bitset(a, limit);
    assert(got == expected);
    for (int target = 0; target <= limit; ++target) {
        auto [ok, ids] = subset_sum_restore(a, target);
        assert(ok == expected[target]);
        if (!ok || !target) assert(ids.empty());
        __int128_t sum = 0;
        int prev = -1;
        for (int i : ids) {
            assert(prev < i && i < n);
            sum += a[i];
            prev = i;
        }
        if (ok) assert(sum == target);
    }
}

int main() {
    check<int>({}, 0);
    check<int>({}, 80);
    check<int>({0, 0, 0, 0}, 10);
    for (int limit : {0, 1, 62, 63, 64, 65, 127, 128, 129, 255, 256, 257, 511}) {
        check<long>({0, 1, 63, 64, 65, 127, 128, 129, std::numeric_limits<long>::max()}, limit);
    }
    check<std::uint64_t>({1, 3, 5, 64, std::numeric_limits<std::uint64_t>::max()}, 70);
    std::mt19937 gen(271828);
    for (int it = 0; it < 1000; ++it) {
        std::vector<int> a(gen() % 12);
        for (int& x : a) x = int(gen() % 140);
        check(a, int(gen() % 400));
    }
    // 1 から 2^19 までの 2 冪で 2^20 未満の全てを作れる。
    std::vector<int> powers;
    for (int i = 0; i < 20; ++i) powers.push_back(1 << i);
    auto all = subset_sum_bitset(powers, 1 << 20);
    for (int i = 0; i < (1 << 20); ++i) assert(all[i]);
    assert(!all.back());
    auto [ok, ids] = subset_sum_restore(powers, (1 << 20) - 1);
    assert(ok && ids.size() == 20);
}
