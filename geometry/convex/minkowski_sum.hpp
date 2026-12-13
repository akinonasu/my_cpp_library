#pragma once
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>
#include "../geometry.hpp"

// 凸多角形のミンコフスキー和。入力は周上の順（時計回りでも可）。点・線分・辺上の点にも対応。
// 片方が空なら空。辞書順最小から反時計回りに、辺の途中の点と末尾の始点を除いて返す。
// 入力点数 n+m は int、出力座標は long に収まること。時間・追加空間 O(n+m)。
inline std::vector<Point> minkowski_sum(const std::vector<Point>& a, const std::vector<Point>& b) {
    if (a.empty() || b.empty()) return {};
    using Wide = __int128_t;
    auto turn = [](Point p, Point q, Point r, Point s) {
        // (q-p) と (s-r) の外積の符号。long 全域の座標差でも積の絶対値は 128 bit に収まる。
        auto product = [](Wide x, Wide y) {
            bool neg = (x < 0 && y > 0) || (x > 0 && y < 0);
            __uint128_t v = __uint128_t(x < 0 ? -x : x) * __uint128_t(y < 0 ? -y : y);
            return std::pair{!neg, neg ? ~v : v};  // 負なら絶対値の降順
        };
        auto l = product(Wide(q.x) - p.x, Wide(s.y) - r.y);
        auto h = product(Wide(q.y) - p.y, Wide(s.x) - r.x);
        return (l > h) - (l < h);
    };
    auto normalize = [&](std::vector<Point> p) {
        p.erase(std::unique(p.begin(), p.end()), p.end());
        if (p.size() > 1 && p.front() == p.back()) p.pop_back();
        if (p.size() == 1) return p;
        int n = int(p.size()), dir = 0;
        std::vector<Point> q;
        for (int i = 0; i < n; ++i) {
            int t = turn(p[i ? i - 1 : n - 1], p[i], p[i], p[(i + 1) % n]);
            if (t == 0) continue;
            dir = t;
            q.push_back(p[i]);
        }
        if (q.empty()) {
            auto [l, r] = std::minmax_element(p.begin(), p.end());
            return std::vector<Point>{*l, *r};
        }
        if (dir < 0) std::reverse(q.begin(), q.end());
        std::rotate(q.begin(), std::min_element(q.begin(), q.end()), q.end());
        return q;
    };
    auto p = normalize(a), q = normalize(b);
    int n = int(p.size()), m = int(q.size());
    // 辞書順最小の点から始めると、辺の偏角は真下を最後とする昇順。平行で同方向なら同時に進む。
    int i = 0, j = 0, end_p = n == 1 ? 0 : n, end_q = m == 1 ? 0 : m;
    std::vector<Point> ans;
    do {
        Point u = p[i % n], v = q[j % m];
        ans.push_back(u + v);
        if (i == end_p) ++j;
        else if (j == end_q) ++i;
        else {
            Point x = p[(i + 1) % n], y = q[(j + 1) % m];
            int d = (u < x) != (v < y) ? (u < x ? 1 : -1) : turn(u, x, v, y);
            if (d >= 0) ++i;
            if (d <= 0) ++j;
        }
    } while (i < end_p || j < end_q);
    return ans;
}
