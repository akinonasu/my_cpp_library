#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include "real_point.hpp"

// 実数座標の基本操作。引数は RealPoint または Point。結果は long double の近似値で、
// 座標差と途中の演算結果が有限であること。どの操作も時間・追加空間 O(1)。
// p を center の周りに radians ラジアン反時計回りに回す。中心の既定値は原点。
inline RealPoint rotate_point(RealPoint p, long double radians, RealPoint center = {}) {
    long double c = std::cos(radians), s = std::sin(radians);
    long double x = p.x - center.x, y = p.y - center.y;
    // 小回転は center からではなく p からの差を足す。cos(θ)-1 の桁落ちも避ける。
    if (c > 0.5L) {
        c = -s * s / (1 + c);
        center = p;
    }
    return {center.x + std::fma(c, x, -s * y), center.y + std::fma(s, x, c * y)};
}

namespace internal {

// 2 の冪で方向をスケールし、長さの二乗のオーバーフロー・アンダーフローを防ぐ。
inline RealPoint real_line_direction(RealPoint a, RealPoint b) {
    long double x = b.x - a.x, y = b.y - a.y;
    assert(x != 0 || y != 0);
    int exponent;
    std::frexp(std::max(std::abs(x), std::abs(y)), &exponent);
    return {std::scalbn(x, -exponent), std::scalbn(y, -exponent)};
}

// ab + cd。打ち消しが大きいときも、cd を先に丸めた誤差を補う。
inline long double real_sum_products(long double a, long double b, long double c, long double d) {
    long double cd = c * d;
    return std::fma(a, b, cd) + std::fma(c, d, -cd);
}

} // namespace internal

// p から直線 ab に下ろした垂線の足。a != b。線分の外でも端点に丸めない。
inline RealPoint project_onto_line(RealPoint p, RealPoint a, RealPoint b) {
    auto [dx, dy] = internal::real_line_direction(a, b);
    long double x = p.x - a.x, y = p.y - a.y, norm2 = dx * dx + dy * dy;
    long double t = internal::real_sum_products(dx, x, dy, y) / norm2;
    long double h = internal::real_sum_products(dx, y, -dy, x) / norm2;
    // 足 = a + t(dx, dy) = p + h(dy, -dx)。各軸で移動が小さい式を使う。
    return {std::abs(t * dx) < std::abs(h * dy) ? std::fma(t, dx, a.x) : std::fma(h, dy, p.x),
            std::abs(t * dy) < std::abs(h * dx) ? std::fma(t, dy, a.y) : std::fma(-h, dx, p.y)};
}

// p を直線 ab に関して対称移動した点。a != b。
inline RealPoint reflect_across_line(RealPoint p, RealPoint a, RealPoint b) {
    auto foot = project_onto_line(p, a, b);
    return {std::fma(2.0L, foot.x, -p.x), std::fma(2.0L, foot.y, -p.y)};
}

// p から無限に延びる直線 ab までの距離。a != b。線分までなら point_segment_distance。
inline long double point_line_distance(RealPoint p, RealPoint a, RealPoint b) {
    auto [dx, dy] = internal::real_line_direction(a, b);
    long double det = internal::real_sum_products(dx, p.y - a.y, -dy, p.x - a.x);
    return std::abs(det) / std::hypot(dx, dy);
}
