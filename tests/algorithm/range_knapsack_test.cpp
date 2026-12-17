#include "algorithm/range_knapsack.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <utility>
#include <vector>

void check(const std::vector<std::pair<int, long>>& items, std::mt19937& rng) {
    int n = int(items.size());
    std::vector<RangeKnapsackQuery> queries;
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r)
            for (int c = 0; c <= 8; ++c) queries.push_back({l, r, c});
    queries.push_back({0, n, 0});
    std::shuffle(queries.begin(), queries.end(), rng);
    auto ans = range_knapsack(items, queries);
    assert(ans.size() == queries.size());
    for (int j = 0; j < int(queries.size()); ++j) {
        auto [l, r, capacity] = queries[j];
        long best = 0;
        for (int mask = 0; mask < (1 << (r - l)); ++mask) {
            long w = 0, v = 0;
            for (int i = l; i < r; ++i) {
                if ((mask >> (i - l)) & 1) {
                    w += items[i].first;
                    v += items[i].second;
                }
            }
            if (w <= capacity) best = std::max(best, v);
        }
        assert(ans[j] == best);
    }
}

int main() {
    assert(range_knapsack({{1, 2}}, {}).empty());
    assert((range_knapsack({{0, LONG_MAX}, {0, LONG_MIN}, {INT_MAX, 0}},
                           {{0, 3, 0}, {1, 3, 0}, {0, 1, INT_MAX}, {0, 0, INT_MAX}}) ==
            std::vector<long>{LONG_MAX, 0, LONG_MAX, 0}));

    std::mt19937 rng(426);
    const std::pair<int, long> choices[] = {{0, -1}, {0, 3}, {1, 0}, {1, 2}, {2, 5}};
    for (int n = 0, count = 1; n <= 4; ++n, count *= 5) {
        for (int code = 0; code < count; ++code) {
            int x = code;
            std::vector<std::pair<int, long>> items(n);
            for (auto& item : items) {
                item = choices[x % 5];
                x /= 5;
            }
            check(items, rng);
        }
    }
    for (int n = 5; n <= 10; ++n) {
        for (int t = 0; t < 64; ++t) {
            std::vector<std::pair<int, long>> items(n);
            for (auto& [w, v] : items) {
                w = int(rng() % 11);
                v = (long(rng() % 20) - 5) * 1000000000L;
            }
            check(items, rng);
        }
    }

    // 分割点ごとに必要な容量・行数が変わる、2 のべきでない長さ。
    constexpr int n = 1031;
    std::vector<std::pair<int, long>> items(n, {1, 1000000000});
    std::vector<RangeKnapsackQuery> queries;
    for (int i = 0; i < n; ++i) {
        queries.push_back({0, i + 1, i % 501});
        queries.push_back({i, n, 500});
        queries.push_back({i, std::min(i + 2, n), i % 3});
    }
    auto ans = range_knapsack(items, queries);
    for (int j = 0; j < int(queries.size()); ++j) {
        auto [l, r, capacity] = queries[j];
        assert(ans[j] == 1000000000L * std::min(capacity, r - l));
    }
}
