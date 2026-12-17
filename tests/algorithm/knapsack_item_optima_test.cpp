#include "algorithm/knapsack_item_optima.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <utility>
#include <vector>

void check(int capacity, const std::vector<std::pair<int, long>>& items) {
    int n = int(items.size());
    auto ans = knapsack_item_optima(capacity, items);
    assert(int(ans.size()) == n);

    // 部分集合を全列挙し、各品物を含む場合と含まない場合の最大値を別々に求める。
    std::vector<long> without(n);
    std::vector<std::pair<bool, long>> with(n);
    for (int mask = 0; mask < (1 << n); ++mask) {
        long weight = 0, value = 0;
        for (int i = 0; i < n; ++i) {
            if ((mask >> i) & 1) {
                weight += items[i].first;
                value += items[i].second;
            }
        }
        if (weight > capacity) continue;
        for (int i = 0; i < n; ++i) {
            if ((mask >> i) & 1) with[i] = std::max(with[i], std::pair{true, value});
            else without[i] = std::max(without[i], value);
        }
    }
    for (int i = 0; i < n; ++i) {
        assert(ans[i].without == without[i]);
        assert(ans[i].with == with[i]);
    }
}

int main() {
    check(0, {});
    check(0, {{0, LONG_MIN}});
    check(0, {{0, LONG_MAX}, {INT_MAX, 0}, {0, LONG_MIN}});
    check(4, {{2, 3}, {2, 3}, {4, 6}, {5, 9}, {0, 1}});

    std::mt19937 rng(441);
    for (int n = 1; n <= 12; ++n) {
        for (int t = 0; t < 100; ++t) {
            std::vector<std::pair<int, long>> items(n);
            for (auto& [w, v] : items) {
                w = int(rng() % 8);
                v = (long(rng() % 11) - 3) * 1000000000L;
            }
            check(int(rng() % 24), items);
        }
    }

    // ブロックがちょうど埋まる場合と、末尾だけ短い場合。
    for (int n : {80, 81, 82}) {
        std::vector<std::pair<int, long>> items(n, {1, 3});
        for (auto [without, with] : knapsack_item_optima(n, items)) {
            assert(without == 3 * (n - 1));
            assert(with.first && with.second == 3 * n);
        }
    }
}
