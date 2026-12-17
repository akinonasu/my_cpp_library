#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <utility>
#include <vector>

struct RangeKnapsackQuery {
    int l, r, capacity;
};

// 各 [l, r) の品物 {重さ, 価値} を 0 個か 1 個ずつ選び、重さが capacity 以下での最大価値を入力順に返す。
// 空区間は 0。重さ・容量は非負。正の価値の総和は long、品物数 n とクエリ数 q は int に収まること。
// 最大容量を K として時間 O((K+1)(n log(n+1)+q))、追加空間 O(n(K+1)+q)。
inline std::vector<long> range_knapsack(const std::vector<std::pair<int, long>>& items,
                                        const std::vector<RangeKnapsackQuery>& queries) {
    int n = int(items.size()), q = int(queries.size());
    if (q == 0) return {};
    std::vector<long> ans(q);
    struct Bucket {
        int left, right, limit;
        std::vector<int> ids;
    };
    std::vector<Bucket> buckets(n, {n, 0, 0, {}});
    long cells = 0;
    for (int j = 0; j < q; ++j) {
        auto [l, r, capacity] = queries[j];
        assert(0 <= l && l <= r && r <= n && capacity >= 0);
        if (l == r) continue;
        if (r - l == 1) {
            auto [w, v] = items[l];
            assert(w >= 0);
            if (w <= capacity) ans[j] = std::max(0L, v);
            continue;
        }
        // 両端の添字が異なる最上位ビットから、二分木で初めて左右に分かれる境界 m を求める。
        int half = int(std::bit_floor(unsigned(l ^ (r - 1))));
        int m = (r - 1) & ~(half - 1);
        auto& [left, right, limit, ids] = buckets[m];
        ids.push_back(j);
        left = std::min(left, l);
        right = std::max(right, r);
        limit = std::max(limit, capacity);
        cells = std::max(cells, (right - left + 1L) * (limit + 1L));
    }

    std::vector<long> dp(cells);
    for (int m = 1; m < n; ++m) {
        const auto& [left, right, limit, ids] = buckets[m];
        if (ids.empty()) continue;
        // row(i) は m と i の間の区間の DP。必要な行・容量だけを作り、次の境界でも領域を使い回す。
        long width = long(limit) + 1;
        auto row = [&](int i) { return dp.data() + (i - left) * width; };
        std::fill_n(row(m), width, 0L);
        auto extend = [&](int from, int to) {
            auto [w, v] = items[std::min(from, to)];
            assert(w >= 0);
            const long* prev = row(from);
            long* cur = row(to);
            std::copy_n(prev, std::min<long>(w, width), cur);
            for (long c = w; c < width; ++c) cur[c] = std::max(prev[c], prev[c - w] + v);
        };
        for (int i = m; i > left; --i) extend(i, i - 1);
        for (int i = m; i < right; ++i) extend(i, i + 1);

        // 左右の容量配分を全て試す。各側は割り当てを使い切らなくてもよい。
        for (int j : ids) {
            auto [l, r, capacity] = queries[j];
            const long* a = row(l);
            const long* b = row(r);
            long best = 0;
            for (int c = capacity; c >= 0; --c) best = std::max(best, a[c] + b[capacity - c]);
            ans[j] = best;
        }
    }
    return ans;
}
