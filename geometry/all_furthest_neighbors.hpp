#pragma once
#include <algorithm>
#include <vector>
#include "geometry.hpp"

// 狭義凸多角形の各頂点から最も遠い頂点の添字。同距離なら入力の周順でその頂点から最初のもの。
// 時計回り・反時計回りとも可。空なら空、1 点なら {-1}。距離の二乗は符号付き 128 bit に収まること。
// 時間 O(n log(n+1))、出力以外の追加空間 O(log(n+1))。
inline std::vector<int> all_furthest_neighbors(const std::vector<Point>& hull) {
    int n = int(hull.size());
    std::vector<int> ans(n, -1);
    if (n < 2) return ans;

    // i の候補を [i+1, i+n) に展開すると最遠添字 f は広義単調増加。
    // i < j < f[j] < f[i] なら、最遠先を交換して凸四角形の対角線にすると距離の和が増え、矛盾する。
    auto solve = [&](auto&& self, int l, int r, long lo, long hi) -> void {
        if (l == r) return;
        int i = l + (r - l) / 2;
        long best = std::max(lo, long(i) + 1);
        auto dist = [&](long j) { return squared_distance(hull[i], hull[j < n ? j : j - n]); };
        auto d = dist(best);
        for (long j = best + 1; j < std::min(hi, long(i) + n); ++j) {
            auto x = dist(j);
            if (d < x) {
                d = x;
                best = j;
            }
        }
        ans[i] = int(best < n ? best : best - n);
        self(self, l, i, lo, best + 1);
        self(self, i + 1, r, best, hi);
    };
    solve(solve, 0, n, 1, 2L * n - 1);
    return ans;
}
