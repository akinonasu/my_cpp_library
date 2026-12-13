#pragma once
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <utility>
#include <vector>
#include "../geometry.hpp"

// 最も近い 2 点の元の添字 {i, j}（i < j）。同距離なら辞書順最小、2 点未満なら {-1, -1}。
// 同じ座標の別の点も選べる。距離の二乗は符号付き 128 bit に収まること。
// 分割統治法で時間 O(n log(n+1))、追加空間 O(n)。
inline std::pair<int, int> closest_pair(const std::vector<Point>& points) {
    int n = int(points.size());
    if (n < 2) return {-1, -1};
    std::vector<int> order(n), buf(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        return points[i] == points[j] ? i < j : points[i] < points[j];
    });
    std::pair<int, int> ans{0, 1};
    auto best = squared_distance(points[0], points[1]);
    auto check = [&](int i, int j) {
        if (i > j) std::swap(i, j);
        auto d = squared_distance(points[i], points[j]);
        if (d < best || (d == best && std::pair{i, j} < ans)) {
            best = d;
            ans = {i, j};
        }
    };
    // 重複点を先に処理して、帯の中に同一点が多数残る場合を避ける。
    for (int i = 1; i < n; ++i) {
        if (points[order[i - 1]] == points[order[i]]) check(order[i - 1], order[i]);
    }
    if (best == 0) return ans;

    auto by_y = [&](int i, int j) { return points[i].y < points[j].y; };
    // 区間を x 順で受け取り、y 順にして返す。
    auto solve = [&](auto& self, int l, int r) -> void {
        if (r - l <= 1) return;
        int m = l + (r - l) / 2;
        long x = points[order[m]].x;
        self(self, l, m);
        self(self, m, r);
        auto it = order.begin();
        std::merge(it + l, it + m, it + m, it + r, buf.begin(), by_y);
        std::copy_n(buf.begin(), r - l, it + l);
        int count = 0;
        for (int k = l; k < r; ++k) {
            int i = order[k];
            __int128_t dx = __int128_t(points[i].x) - x;
            if (dx * dx > best) continue;
            for (int t = count - 1; t >= 0; --t) {
                int j = buf[t];
                __int128_t dy = __int128_t(points[i].y) - points[j].y;
                if (dy * dy > best) break;
                check(i, j);
            }
            buf[count++] = i;
        }
    };
    solve(solve, 0, n);
    return ans;
}
