#pragma once
#include <cstdint>
#include <vector>

// 整数軸の全位置 i について Σ_j w[j] * |i - j| を返す。空配列なら空、負の重みも可。
// 要素数 n は int、各答えは long に収まること。時間 O(n)、出力を除く追加空間 O(1)。
inline std::vector<long> weighted_absolute_sums(const std::vector<long>& w) {
    int n = int(w.size());
    __int128_t total = 0, cost = 0;
    for (int j = 0; j < n; ++j) {
        total += w[j];
        cost += __int128_t(j) * w[j];
    }

    std::vector<long> ans(n);
    __int128_t left = 0;
    for (int i = 0; i < n; ++i) {
        ans[i] = long(cost);
        // i から i+1 へ動くと、j <= i の距離は 1 増え、残りは 1 減る。
        left += w[i];
        cost += left - (total - left);
    }
    return ans;
}
