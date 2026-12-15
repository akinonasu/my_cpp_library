#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <compare>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>
#include "geometry.hpp"

// 点集合を覆う最小の円。中心 (x, y) と半径 radius は近似値。空集合はすべて 0。
// 各座標の絶対値は 10^9 以下。重複・一直線上の点も可。内外判定は整数で行う。
// ランダムな挿入順で期待時間 O(n)、最悪 O(n^3)、追加空間 O(n)。seed を指定すると再現可能。
struct EnclosingCircle {
    long double x, y, radius;
};

namespace internal {

inline EnclosingCircle minimum_enclosing_circle_impl(const std::vector<Point>& points, std::uint64_t seed, std::vector<bool>* boundary) {
    if (points.empty()) return {};
    auto p = points;
    std::shuffle(p.begin(), p.end(), std::mt19937_64(seed));
    int n = int(p.size());

    // 円周上の a を基準に、中心を a + (x, y) / (2d), d > 0 と表す。
    // 座標差は 2×10^9 以下、d ≦ 8×10^18、|x|, |y| ≦ 3.2×10^28。
    // 判定式は左辺 ≦ 6.4×10^37、右辺の絶対値 ≦ 1.28×10^38。差を取らずに比較する。
    Point a = p[0];
    __int128_t x = 0, y = 0, d = 1;
    auto compare = [&](Point q) {
        Point w = q - a;
        return d * dot_wide(w, w) <=> x * w.x + y * w.y;
    };
    for (int i = 1; i < n; ++i) {
        if (compare(p[i]) <= 0) continue;
        // 円外の点を新しい円周上に固定し、それまでの点を順に入れ直す。
        a = p[i];
        x = y = 0;
        d = 1;
        for (int j = 0; j < i; ++j) {
            if (compare(p[j]) <= 0) continue;
            Point u = p[j] - a;
            x = u.x;
            y = u.y;
            d = 1;
            for (int k = 0; k < j; ++k) {
                if (compare(p[k]) <= 0) continue;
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
    if (boundary) {
        boundary->resize(n);
        for (int i = 0; i < n; ++i) (*boundary)[i] = compare(points[i]) == 0;
    }
    long double scale = 2 * d;
    return {(2 * d * a.x + x) / scale, (2 * d * a.y + y) / scale,
            std::hypot(static_cast<long double>(x), static_cast<long double>(y)) / scale};
}

} // namespace internal

inline EnclosingCircle minimum_enclosing_circle(const std::vector<Point>& points, std::uint64_t seed = std::random_device{}()) {
    return internal::minimum_enclosing_circle_impl(points, seed, nullptr);
}

// 円と、入力順に各点が円周上にあるかを返す。条件・計算量は上と同じ。
// 円を決めた点に限らず、円周上の重複点もすべて true。空集合なら判定列も空。
inline std::pair<EnclosingCircle, std::vector<bool>> minimum_enclosing_circle_with_boundary(const std::vector<Point>& points, std::uint64_t seed = std::random_device{}()) {
    std::pair<EnclosingCircle, std::vector<bool>> result;
    result.first = internal::minimum_enclosing_circle_impl(points, seed, &result.second);
    return result;
}
