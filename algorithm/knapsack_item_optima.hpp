#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

struct KnapsackItemOptimum {
    long without;
    std::pair<bool, long> with;
};

// 0-1 ナップサック。各品物を除く場合の最大価値 without と、必ず選ぶ場合の {可否, 最大価値} with を返す。
// 品物は {重さ, 価値}。容量 W と重さは非負。重さが W を超える品物の with は {false, 0}。
// 品物数 n は int、正の価値の総和は long に収まること。品物が空なら空配列。
// 時間 O(n(W+1))、返り値を除く追加空間 O(√n (W+1))。
inline std::vector<KnapsackItemOptimum> knapsack_item_optima(int capacity, const std::vector<std::pair<int, long>>& items) {
    assert(capacity >= 0);
    int n = int(items.size());
    if (n == 0) return {};
    for (int i = 0; i < n; ++i) assert(items[i].first >= 0);

    using Row = std::vector<long>;
    auto add = [&](Row& dp, int i) {
        auto [w, v] = items[i];
        if (v <= 0) return;
        for (int c = capacity; c >= w; --c) dp[c] = std::max(dp[c], dp[c - w] + v);
    };

    // 左側の DP はブロックの先頭だけ保存し、処理中のブロック内だけ各位置の直前まで復元する。
    int width = 1;
    while (long(width) * width < n) ++width;
    int blocks = (n - 1) / width + 1;
    std::vector<Row> prefix(blocks), left(width);
    prefix[0].resize(long(capacity) + 1);
    for (int b = 1; b < blocks; ++b) {
        prefix[b] = prefix[b - 1];
        for (int i = (b - 1) * width; i < b * width; ++i) add(prefix[b], i);
    }

    Row right(long(capacity) + 1);
    std::vector<KnapsackItemOptimum> ans(n);
    for (int b = blocks - 1; b >= 0; --b) {
        int l = b * width, r = l + std::min(width, n - l);
        left[0] = prefix[b];
        for (int j = 1; j < r - l; ++j) {
            left[j] = left[j - 1];
            add(left[j], l + j - 1);
        }
        for (int i = r - 1; i >= l; --i) {
            // i を除いた [0, i) と [i+1, n) に残りの容量を分配する。
            auto best = [&](int limit) {
                long value = 0;
                for (int c = limit; c >= 0; --c) value = std::max(value, left[i - l][c] + right[limit - c]);
                return value;
            };
            auto [w, v] = items[i];
            ans[i].without = best(capacity);
            if (w <= capacity) ans[i].with = {true, best(capacity - w) + v};
            add(right, i);
        }
    }
    return ans;
}
