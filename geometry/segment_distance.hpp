#pragma once
#include <algorithm>
#include <cmath>

#include "geometry.hpp"

// 点 p と両端を含む線分 ab のユークリッド距離。長さ 0 の線分は点として扱う。
// 各軸で入力座標の最大値と最小値の差が long に収まること。時間・空間 O(1)。
// 垂線の足の判定と外積は整数で計算し、最後の距離だけを long double で近似する。
inline long double point_segment_distance(Point p, Point a, Point b) {
    if (dot_wide(b - a, p - a) <= 0) return std::sqrt(static_cast<long double>(squared_distance(p, a)));
    if (dot_wide(a - b, p - b) <= 0) return std::sqrt(static_cast<long double>(squared_distance(p, b)));
    return std::abs(static_cast<long double>(cross_wide(a, b, p))) / std::sqrt(static_cast<long double>(squared_distance(a, b)));
}

// 線分 ab と cd の最短距離。交差・接触・重なりは 0。座標の条件は上と同じ。時間・空間 O(1)。
inline long double segment_distance(Point a, Point b, Point c, Point d) {
    if (intersect(a, b, c, d)) return 0;
    return std::min({point_segment_distance(a, c, d), point_segment_distance(b, c, d),
                     point_segment_distance(c, a, b), point_segment_distance(d, a, b)});
}
