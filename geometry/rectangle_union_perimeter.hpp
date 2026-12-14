#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <vector>

// 軸に平行な長方形の和集合の周長（穴の周も含む）。空なら 0。
// 各要素は {xl, xr, yl, yr}。xl <= xr, yl <= yr とし、幅・高さが 0 なら無視する。
// 座標は long 全域、長方形数 n の 2 倍は int に収まること。時間 O(n log(n+1))、追加空間 O(n)。
inline __int128_t rectangle_union_perimeter(const std::vector<std::array<long, 4>>& rectangles) {
    struct Event {
        long x, l, r;
        int delta;
    };
    __int128_t ans = 0;
    // x 方向の走査で縦辺の長さを求め、軸を交換して横辺も足す。
    for (int dir = 0; dir < 2; ++dir) {
        std::vector<Event> events;
        std::vector<long> ys;
        for (auto [xl, xr, yl, yr] : rectangles) {
            assert(xl <= xr && yl <= yr);
            if (xl == xr || yl == yr) continue;
            if (dir) {
                std::swap(xl, yl);
                std::swap(xr, yr);
            }
            events.push_back({xl, yl, yr, 1});
            events.push_back({xr, yl, yr, -1});
            ys.push_back(yl);
            ys.push_back(yr);
        }
        if (events.empty()) return 0;
        // 同じ x では追加を先に行う。境界の両側で覆われる区間は長さに寄与しない。
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
            return a.x != b.x ? a.x < b.x : a.delta > b.delta;
        });
        std::sort(ys.begin(), ys.end());
        ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
        int m = int(ys.size()) - 1;
        std::vector<int> cover(4L * m);
        std::vector<__int128_t> len(4L * m);
        auto add = [&](auto& self, long k, int l, int r, int ql, int qr, int delta) -> void {
            if (ql <= l && r <= qr) {
                cover[k] += delta;
            } else {
                int mid = l + (r - l) / 2;
                if (ql < mid) self(self, 2 * k, l, mid, ql, qr, delta);
                if (mid < qr) self(self, 2 * k + 1, mid, r, ql, qr, delta);
            }
            if (cover[k]) len[k] = __int128_t(ys[r]) - ys[l];
            else len[k] = r - l == 1 ? 0 : len[2 * k] + len[2 * k + 1];
        };
        for (auto [x, l, r, delta] : events) {
            int ql = int(std::lower_bound(ys.begin(), ys.end(), l) - ys.begin());
            int qr = int(std::lower_bound(ys.begin(), ys.end(), r) - ys.begin());
            auto before = len[1];
            add(add, 1, 0, m, ql, qr, delta);
            ans += (len[1] - before) * delta;
        }
    }
    return ans;
}
