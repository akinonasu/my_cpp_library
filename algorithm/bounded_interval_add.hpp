#pragma once
#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <limits>
#include <vector>

// 全要素 0 の列に長さ 1〜max_len の半開区間への +1 を繰り返し、ちょうど a にする最小回数。
// max_len >= 1、a は非負整数列、要素数 n は int、答えは long に収まること。空なら 0。
// max_len > n も可。時間 O(n)、追加空間 O(min(n, max_len))。
template <std::integral T>
long min_bounded_interval_add_count(const std::vector<T>& a, int max_len) {
    assert(max_len >= 1);
    assert(a.size() <= static_cast<std::size_t>(std::numeric_limits<int>::max()));
    int n = int(a.size());
    if (n == 0) return 0;
    int k = std::min(n, max_len);
    std::vector<long> dp(k);
    long ans = 0, prev = 0;
    int j = 0;
    for (T value : a) {
        long x = long(value);
        assert(x >= 0);
        // dp[j]: 直近 k 列より前の累積開始数。増加分と長さ制限の下界を両方満たす。
        ans = std::max(ans + std::max(0L, x - prev), dp[j] + x);
        dp[j] = ans;
        prev = x;
        if (++j == k) j = 0;
    }
    return ans;
}
