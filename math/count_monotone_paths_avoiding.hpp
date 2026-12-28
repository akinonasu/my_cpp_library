#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>

#include "combination.hpp"

// h×w の盤面で、(0,0) から (h-1,w-1) まで右・下に進み、blocked のマスを避ける経路数。
// h,w>0、壁は盤面内の0始まり (row,col)。重複可、始点・終点が壁なら0。
// Mint::mod() は素数、h+w-2 < mod。壁の入力数 B は int 未満。
// 時間 O(h+w+B^2+log mod)、追加空間 O(h+w+B)。Bが少ない盤面向け。
template <class Mint>
Mint count_monotone_paths_avoiding(int h, int w, const std::vector<std::pair<int, int>>& blocked) {
    assert(h > 0 && w > 0 && blocked.size() < std::size_t(std::numeric_limits<int>::max()));
    long steps = long(h) + w - 2;
    assert(Mint::mod() >= 2 && steps < Mint::mod());
    std::vector<std::pair<int, int>> points = blocked;
    assert(std::all_of(points.begin(), points.end(), [&](auto p) {
        return 0 <= p.first && p.first < h && 0 <= p.second && p.second < w;
    }));
    std::sort(points.begin(), points.end());
    points.erase(std::unique(points.begin(), points.end()), points.end());
    std::pair<int, int> goal{h - 1, w - 1};
    if (!points.empty() && (points.front() == std::pair{0, 0} || points.back() == goal)) return 0;
    points.push_back(goal);
    int n = int(points.size());
    Combination<Mint> comb(std::size_t(steps) + 1);
    std::vector<Mint> dp(n);
    // 手前の壁を経由せず各点に到達する数を、最初に踏む壁ごとの経路数を引いて求める。
    for (int i = 0; i < n; ++i) {
        auto [r, c] = points[i];
        dp[i] = comb.C(long(r) + c, r);
        for (int j = 0; j < i; ++j) {
            auto [s, t] = points[j];
            if (t <= c) dp[i] -= dp[j] * comb.C(long(r - s) + c - t, r - s);
        }
    }
    return dp.back();
}
