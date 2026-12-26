#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include "geometry.hpp"
#include "real_point.hpp"

// 直線同士・閉線分同士の交点。count は 0, 1, -1（無限）のいずれか。
// 1 なら points[0] が交点。線分で -1 なら points[0], points[1] が重なりの両端（辞書順）。
// 一致する直線には代表端点がない。判定は整数で厳密、返す座標は long double の近似。
struct LinearIntersection {
    int count = 0;
    std::array<RealPoint, 2> points{};
};

namespace internal {

// ax + by + c = 0 の係数を 2 組受け取る。三つの行列式は割る前に整数で求める。
inline LinearIntersection intersect_line_coefficients(__int128_t a, __int128_t b, __int128_t c,
                                                     __int128_t p, __int128_t q, __int128_t r) {
    auto den = a * q - b * p;
    auto x = b * r - c * q;
    auto y = c * p - a * r;
    if (den == 0) return {x == 0 && y == 0 ? -1 : 0, {}};
    return {1, {RealPoint{static_cast<long double>(x) / den, static_cast<long double>(y) / den}}};
}

}  // namespace internal

// 2 直線の交点。両方とも有効な直線であること。係数が long なら途中の積差は 128 bit に収まる。
// 時間・追加空間 O(1)。
inline LinearIntersection line_intersection(const Line& l, const Line& m) {
    assert((l.a != 0 || l.b != 0) && (m.a != 0 || m.b != 0));
    return internal::intersect_line_coefficients(l.a, l.b, l.c, m.a, m.b, m.c);
}

// a,b を通る直線と c,d を通る直線の交点。a != b, c != d。
// 座標から作る係数、その積・差が符号付き 128 bit に収まること（各座標の絶対値 10^9 以下なら十分）。
// 分子・分母を直接計算し、Line の正規化は不要。時間・追加空間 O(1)。
inline LinearIntersection line_intersection(Point a, Point b, Point c, Point d) {
    assert(a != b && c != d);
    return internal::intersect_line_coefficients(__int128_t(a.y) - b.y, __int128_t(b.x) - a.x, cross_wide(a, b),
                                                 __int128_t(c.y) - d.y, __int128_t(d.x) - c.x, cross_wide(c, d));
}

// 閉線分 ab と cd の交点。長さ 0 の線分は点、端点だけで接するときは 1 点。
// 座標の条件は 4 点版 line_intersection と同じ。交差の有無だけなら intersect でよい。時間・追加空間 O(1)。
inline LinearIntersection segment_intersection(Point a, Point b, Point c, Point d) {
    if (!intersect(a, b, c, d)) return {};
    if (a == b) return {1, {RealPoint(a)}};
    if (c == d) return {1, {RealPoint(c)}};
    if (orientation(a, b, c) != 0 || orientation(a, b, d) != 0) return line_intersection(a, b, c, d);

    // 共通部分が空でない同一直線上では、辞書順が線分に沿った順序になる。
    Point lo = std::max(std::min(a, b), std::min(c, d));
    Point hi = std::min(std::max(a, b), std::max(c, d));
    if (lo == hi) return {1, {RealPoint(lo)}};
    return {-1, {RealPoint(lo), RealPoint(hi)}};
}
