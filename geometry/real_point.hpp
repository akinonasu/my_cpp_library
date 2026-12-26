#pragma once
#include "geometry.hpp"

// 実数座標と近似結果の受け渡しに使う点。整数の Point からは変換できるが、逆変換はしない。
struct RealPoint {
    long double x = 0, y = 0;

    constexpr RealPoint() = default;
    constexpr RealPoint(long double x, long double y) : x(x), y(y) {}
    constexpr RealPoint(Point p) : x(p.x), y(p.y) {}
};
