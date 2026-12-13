#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <random>
#include <vector>
#include "../geometry.hpp"

// 点集合を覆う最小の円。中心 (x, y) と半径 radius は近似値。空集合はすべて 0。
// 各座標の絶対値は 10^9 以下。重複・一直線上の点も可。内外判定は整数で行う。
// ランダムな挿入順で期待時間 O(n)、最悪 O(n^3)、追加空間 O(n)。seed を指定すると再現可能。
struct EnclosingCircle {
    long double x, y, radius;
};

inline EnclosingCircle minimum_enclosing_circle(const std::vector<Point>& points,
                                               std::uint64_t seed = std::random_device{}()) {
    if (points.empty()) return {};
    auto p = points;
    std::shuffle(p.begin(), p.end(), std::mt19937_64(seed));
    int n = int(p.size());

    // 円周上の a を基準に、中心を a + (x, y) / (2d), d > 0 と表す。
    // 座標差は 2×10^9 以下。|x|, |y| は 3.2×10^28 以下で、内積も符号付き 128 bit に収まる。
    Point a = p[0];
    __int128_t x = 0, y = 0, d = 1;
    auto contains = [&](Point q) {
        Point w = q - a;
        return d * dot_wide(w, w) <= x * w.x + y * w.y;
    };
    for (int i = 1; i < n; ++i) {
        if (contains(p[i])) continue;
        // 円外の点を新しい円周上に固定し、それまでの点を順に入れ直す。
        a = p[i];
        x = y = 0;
        d = 1;
        for (int j = 0; j < i; ++j) {
            if (contains(p[j])) continue;
            Point u = p[j] - a;
            x = u.x;
            y = u.y;
            d = 1;
            for (int k = 0; k < j; ++k) {
                if (contains(p[k])) continue;
                // 3 点の外接円。一直線なら中間の点が円外だったことに矛盾する。
                Point v = p[k] - a;
                d = cross_wide(u, v);
                assert(d != 0);
                auto uu = dot_wide(u, u), vv = dot_wide(v, v);
                x = uu * v.y - vv * u.y;
                y = vv * u.x - uu * v.x;
                if (d < 0) {
                    d = -d;
                    x = -x;
                    y = -y;
                }
            }
        }
    }
    long double scale = 2 * d;
    return {(2 * d * a.x + x) / scale, (2 * d * a.y + y) / scale,
            std::hypot(static_cast<long double>(x), static_cast<long double>(y)) / scale};
}
