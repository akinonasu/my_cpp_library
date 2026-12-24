#pragma once
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <utility>
#include "geometry.hpp"

// 円周同士・円周と直線の交点。各座標の絶対値と半径は 10^9 以下。半径 0 は 1 点。
// count は交点数（無限なら -1）。有限なら points の先頭 count 個が交点 {x, y}。
// 個数は整数演算で正確に判定し、座標は long double の近似値。各操作は時間・空間 O(1)。
struct CircleIntersections {
    int count = 0;
    std::array<std::pair<long double, long double>, 2> points{};
};

namespace internal {

// 中心 c、半径 r の円を m * dot(v, p-c) = k で切る。v は非零、m は 1 または 2。
inline CircleIntersections circle_chord(Point c, long r, Point v, int m, __int128_t k) {
    auto d = dot_wide(v, v);
    auto h = d * m * m * r * r - k * k;
    if (h < 0) return {};
    // 弦の中点に、v と垂直な方向のずれを加減する。
    long double den = d * m;
    long double x = (d * m * c.x + k * v.x) / den;
    long double y = (d * m * c.y + k * v.y) / den;
    long double t = std::sqrt(static_cast<long double>(h)) / den;
    return {h == 0 ? 1 : 2, {{{x - t * v.y, y + t * v.x}, {x + t * v.y, y - t * v.x}}}};
}

} // namespace internal

// 円周に共通点があるか。座標・半径の条件は circle_intersections と同じ。
// 内外接・一致・半径 0 の点も含み、円板の包含だけでは真にならない。整数演算のみ、時間・空間 O(1)。
inline bool circumferences_intersect(Point a, long r, Point b, long s) {
    assert(r >= 0 && s >= 0);
    __int128_t d = squared_distance(a, b);
    __int128_t lo = __int128_t(r) - s, hi = __int128_t(r) + s;
    return lo * lo <= d && d <= hi * hi;
}

// 中心 a, b と半径 r, s。2 点なら a → b の左側が先。
inline CircleIntersections circle_intersections(Point a, long r, Point b, long s) {
    assert(r >= 0 && s >= 0);
    if (a == b) {
        if (r != s) return {};
        if (r > 0) return {-1};
        return {1, {{{a.x, a.y}, {}}}};
    }
    Point v = b - a;
    return internal::circle_chord(a, r, v, 2, dot_wide(v, v) + __int128_t(r) * r - __int128_t(s) * s);
}

// 中心 c、半径 r と異なる 2 点 a, b を通る直線。2 点なら a → b 方向に進んだ側が先。
inline CircleIntersections circle_line_intersections(Point c, long r, Point a, Point b) {
    assert(r >= 0 && a != b);
    return internal::circle_chord(c, r, {b.y - a.y, a.x - b.x}, 1, cross_wide(a, b, c));
}
