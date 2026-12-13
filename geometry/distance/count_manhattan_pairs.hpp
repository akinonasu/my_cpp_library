#pragma once
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>
#include "../../data_structure/fenwick_tree/fenwick_tree.hpp"
#include "../geometry.hpp"

// マンハッタン距離が d 以下の点対 i < j の個数。重複点は別々に数える。d < 0 なら 0。
// 座標は long 全域。点数 n は int に収まること。時間 O(n log(n+2))、追加空間 O(n)。
inline long count_manhattan_pairs(const std::vector<Point>& points, __int128_t d) {
    int n = int(points.size());
    if (d < 0 || n < 2) return 0;
    // 変換後の座標や d との和を long に収める必要はない。
    using Wide = __int128_t;
    if (d >= (Wide(1) << 65) - 2) return long(n) * (n - 1) / 2;
    std::vector<std::pair<Wide, Wide>> p;
    std::vector<Wide> ys;
    p.reserve(n);
    ys.reserve(n);
    for (auto [x, y] : points) {
        p.emplace_back(Wide(x) + y, Wide(x) - y);
        ys.push_back(Wide(x) - y);
    }
    std::sort(p.begin(), p.end());
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    auto index = [&](Wide y) { return int(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
    FenwickTree<int> bit(int(ys.size()));
    // 変換後の距離は max(|Δx|, |Δy|)。x の差が d 以下の先行点だけを木に残す。
    long ans = 0;
    int l = 0;
    for (auto [x, y] : p) {
        while (x - p[l].first > d) bit.add(index(p[l++].second), -1);
        ans += bit.sum(index(y - d), index(y + d + 1));
        bit.add(index(y), 1);
    }
    return ans;
}
