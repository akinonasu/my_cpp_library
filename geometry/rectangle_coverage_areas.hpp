#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <vector>

// 長方形で 1 枚以上、2 枚以上、…、k 枚以上覆われる面積を順に返す（k が小さい場合向き）。
// 各要素は {xl, xr, yl, yr} で [xl, xr) × [yl, yr)。xl <= xr, yl <= yr。重複も 1 枚ずつ数える。
// 座標は long 全域。2n は int に収まり k >= 0。空なら全て 0、k = 0 なら空配列。
// d = min(n,k) として時間 O(k + nd log(n+1))、追加空間 O(k + nd)。
inline std::vector<__uint128_t> rectangle_coverage_areas(
    const std::vector<std::array<long, 4>>& rectangles, int k) {
    assert(k >= 0);
    std::vector<__uint128_t> ans(k);
    if (k == 0) return ans;
    struct Event {
        long x, lo, hi;
        int delta;
    };
    std::vector<Event> events;
    std::vector<long> ys;
    for (auto [xl, xr, yl, yr] : rectangles) {
        assert(xl <= xr && yl <= yr);
        if (xl == xr || yl == yr) continue;
        events.push_back({xl, yl, yr, 1});
        events.push_back({xr, yl, yr, -1});
        ys.push_back(yl);
        ys.push_back(yr);
    }
    if (events.empty()) return ans;
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.x < b.x; });
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    int m = int(ys.size()) - 1, d = std::min(k, int(events.size()) / 2);

    // cover[v] は節点全体を覆う枚数。len[v*d+i] はこの部分木で i+1 枚以上覆われる長さ。
    std::vector<int> cover(4L * m);
    std::vector<unsigned long> len(4L * m * d);
    auto add = [&](auto& self, long v, int l, int r, int a, int b, int delta) -> void {
        if (a <= l && r <= b) {
            cover[v] += delta;
        } else {
            int mid = l + (r - l) / 2;
            if (a < mid) self(self, 2 * v, l, mid, a, b, delta);
            if (mid < b) self(self, 2 * v + 1, mid, r, a, b, delta);
        }
        for (int i = 0; i < d; ++i) {
            int j = i - cover[v];
            if (j < 0) len[v * d + i] = __int128_t(ys[r]) - ys[l];
            else if (r - l == 1) len[v * d + i] = 0;
            else len[v * d + i] = len[2 * v * d + j] + len[(2 * v + 1) * d + j];
        }
    };
    long prev = events.front().x;
    for (auto [x, lo, hi, delta] : events) {
        __uint128_t width = __int128_t(x) - prev;
        for (int i = 0; i < d; ++i) ans[i] += width * len[d + i];
        int a = int(std::lower_bound(ys.begin(), ys.end(), lo) - ys.begin());
        int b = int(std::lower_bound(ys.begin(), ys.end(), hi) - ys.begin());
        add(add, 1, 0, m, a, b, delta);
        prev = x;
    }
    return ans;
}
