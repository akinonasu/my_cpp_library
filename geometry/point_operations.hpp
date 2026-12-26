#pragma once
#include <cstdint>
#include <numeric>
#include "geometry.hpp"

// 向き付き整数ベクトルを、同じ向きで成分が互いに素な最小の一歩にする。零は零のまま。
// long の全域に対応。C = max(|x|, |y|) として時間 O(log(C+2))、追加空間 O(1)。
inline constexpr Point primitive_direction(Point v) {
    auto magnitude = [](long x) { return static_cast<unsigned long>(x < 0 ? -__int128_t(x) : x); };
    unsigned long g = std::gcd(magnitude(v.x), magnitude(v.y));
    if (g == 0) return {};
    return {long(__int128_t(v.x) / g), long(__int128_t(v.y) / g)};
}

// 逆向きも同一視する方向キー。最初の非零成分を正にする。零は零のまま。
// 正規化後の成分は long に収まること。計算量は primitive_direction と同じ。
inline constexpr Point undirected_direction(Point v) {
    Point p = primitive_direction(v);
    if (p < Point{}) return {internal::geometry_long(-__int128_t(p.x)), internal::geometry_long(-__int128_t(p.y))};
    return p;
}

// 原点を中心に反時計回り／時計回りに 90 度回転。y 軸の正方向は上。
// 回転後の成分は long に収まること。時間・追加空間 O(1)。
inline constexpr Point rotate90_ccw(Point p) {
    return {internal::geometry_long(-__int128_t(p.y)), p.x};
}

inline constexpr Point rotate90_cw(Point p) {
    return {p.y, internal::geometry_long(-__int128_t(p.x))};
}
