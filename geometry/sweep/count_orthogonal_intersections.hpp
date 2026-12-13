#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <vector>
#include "../../data_structure/fenwick_tree/fenwick_tree.hpp"

// 端点を含めて交わる水平線分 {xl, xr, y} と垂直線分 {x, yl, yr} の組数。
// xl <= xr, yl <= yr。長さ 0 でも入力側の向きで扱い、重複は別々に数える。同方向同士は対象外。
// 座標は long 全域。合計 n 本に対して時間 O(n log(n+1))、追加空間 O(n)。片方が空なら 0。
inline long count_orthogonal_intersections(const std::vector<std::array<long, 3>>& horizontal,
                                          const std::vector<std::array<long, 3>>& vertical) {
    if (horizontal.empty() || vertical.empty()) return 0;
    struct Event {
        long x, l, r;
        int delta;
    };
    std::vector<Event> events;
    events.reserve(2 * horizontal.size() + vertical.size());
    std::vector<long> ys;
    ys.reserve(horizontal.size());
    for (auto [xl, xr, y] : horizontal) {
        assert(xl <= xr);
        events.push_back({xl, y, y, 1});
        events.push_back({xr, y, y, -1});
        ys.push_back(y);
    }
    for (auto [x, yl, yr] : vertical) {
        assert(yl <= yr);
        events.push_back({x, yl, yr, 0});
    }
    // 同じ x のイベントは追加 → 問い合わせ → 削除の順に処理し、両端を含める。
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
        return a.x != b.x ? a.x < b.x : a.delta > b.delta;
    });
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    FenwickTree<int> active(int(ys.size()));
    long ans = 0;
    for (auto [x, l, r, delta] : events) {
        int i = int(std::lower_bound(ys.begin(), ys.end(), l) - ys.begin());
        if (delta) {
            active.add(i, delta);
        } else {
            int j = int(std::upper_bound(ys.begin(), ys.end(), r) - ys.begin());
            ans += active.sum(i, j);
        }
    }
    return ans;
}
