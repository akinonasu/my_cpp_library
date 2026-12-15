#pragma once
#include <algorithm>
#include <bit>
#include <cstdint>
#include <numeric>
#include <vector>
#include "geometry.hpp"

// 凸包の境界上の全点を同時に取り除き、何回目に消えたかを入力順に返す（最外層は 1）。
// 辺の途中や同じ座標の点も同時に消す。空・全点が同一直線上でも可。
// 整数座標の絶対値は 10^9 以下。時間 O(n log²(n+1))、追加空間 O(n)。
inline std::vector<int> convex_layers(const std::vector<Point>& points) {
    int n = int(points.size());
    if (n == 0) return {};
    std::vector<int> order(n), rank(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) { return points[i] < points[j]; });
    std::vector<Point> p;
    for (int i : order) {
        if (p.empty() || p.back() != points[i]) p.push_back(points[i]);
        rank[i] = int(p.size()) - 1;
    }

    // 各区間の下側凸包は「左の凸包の a まで」と「右の凸包の b から」を橋 a → b でつなぐ。
    // 上側も同様。片方が空なら非空側を直接指し、葉では a = b とする。
    struct Bridge {
        int a = -1, b = -1;
    };
    int m = int(p.size()), size = int(std::bit_ceil(unsigned(m)));
    constexpr int dirty = -2;
    std::vector<int> root(2 * size, dirty);
    std::vector<Bridge> lower(2 * size), upper(2 * size);
    for (int i = 0; i < size; ++i) {
        root[size + i] = i < m ? size + i : -1;
        lower[size + i] = upper[size + i] = {i, i};
    }

    // 座標差は絶対値 2×10^9 以下なので、外積までは long に収まる。
    auto area = [](Point a, Point b, Point c) {
        return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    };

    // 左右の支持線の高さを境界 s で比べる。x を x + εy とみなし、垂直辺も辞書順で処理。
    // s を原点とした高さは外積 / (Δx + εΔy)。分母を払って定数項、一次項の順に比べる。
    auto below = [&](Point a, Point b, Point c, Point d, Point s, int sign) {
        __int128_t u = area(s, b, a), v = area(s, d, c);
        auto diff = u * (d.x - c.x) - v * (b.x - a.x);
        if (diff == 0) diff = u * (d.y - c.y) - v * (b.y - a.y);
        return sign * diff <= 0;
    };

    // 左右の共通接線を O(log n) で求める。下側（sign = 1）では他方の点が支持線より
    // 下ならその側へ傾きを修正。それ以外では、傾きが増すと s での左の支持線は上がり、
    // 右は下がるので、高さを比べれば一方の探索範囲を半分にできる。
    auto tangent = [&](int l, int r, Point s, const std::vector<Bridge>& hull, int sign) {
        while (l < size || r < size) {
            auto [a, b] = hull[l];
            auto [c, d] = hull[r];
            if (sign * area(p[a], p[b], p[c]) < 0) {
                l = root[2 * l];
            } else if (sign * area(p[c], p[d], p[b]) < 0) {
                r = root[2 * r + 1];
            } else if (r >= size || (l < size && below(p[a], p[b], p[c], p[d], s, sign))) {
                l = root[2 * l + 1];
            } else {
                r = root[2 * r];
            }
        }
        return Bridge{l - size, r - size};
    };

    // 層ごとに、削除があった区間だけ橋を張り直す。
    auto rebuild = [&](auto&& self, int k, int l, int r) -> int {
        if (root[k] != dirty) return root[k];
        int mid = (l + r) / 2;
        int a = self(self, 2 * k, l, mid), b = self(self, 2 * k + 1, mid, r);
        if (a == -1 || b == -1) return root[k] = std::max(a, b);
        // 削除だけなら、両端が残っている橋は引き続き共通接線になる。
        auto update = [&](std::vector<Bridge>& hull, int sign) {
            auto [x, y] = hull[k];
            if (x == -1 || root[size + x] == -1 || root[size + y] == -1)
                hull[k] = tangent(a, b, p[mid], hull, sign);
        };
        update(lower, 1);
        update(upper, -1);
        return root[k] = k;
    };

    std::vector<int> depth(m), boundary;
    for (int layer = 1;; ++layer) {
        int top = rebuild(rebuild, 1, 0, size);
        if (top == -1) break;
        boundary.clear();
        auto collect = [&](auto&& self, int k, int l, int r, const std::vector<Bridge>& hull) -> void {
            auto [a, b] = hull[k];
            if (k >= size) {
                if (depth[a] == 0) {
                    depth[a] = layer;
                    boundary.push_back(a);
                }
                return;
            }
            if (l <= a) self(self, root[2 * k], l, std::min(r, a + 1), hull);
            if (b < r) self(self, root[2 * k + 1], std::max(l, b), r, hull);
        };
        collect(collect, top, 0, m, lower);
        collect(collect, top, 0, m, upper);
        for (int i : boundary) {
            root[size + i] = -1;
            for (int k = (size + i) / 2; k && root[k] != dirty; k /= 2) root[k] = dirty;
        }
    }
    std::vector<int> result(n);
    for (int i = 0; i < n; ++i) result[i] = depth[rank[i]];
    return result;
}
