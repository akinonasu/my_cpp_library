#pragma once
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <vector>
#include "polygon.hpp"

// 整数座標の線分・単純多角形の格子点数。多角形は周順で始点を末尾に重ねない。
// 個数は long、外積とその累積和は符号付き 128 bit に収まること。
// 座標差の最大絶対値を C として線分は O(log(C+2))、多角形は O(n log(C+2))。追加空間 O(1)。
namespace internal {

inline unsigned long lattice_steps(Point a, Point b) {
    auto diff = [](long x, long y) {
        return static_cast<unsigned long>(x < y ? __int128_t(y) - x : __int128_t(x) - y);
    };
    return std::gcd(diff(a.x, b.x), diff(a.y, b.y));
}

}  // namespace internal

// 両端を含む。長さ 0 なら 1。
inline long segment_lattice_points(Point a, Point b) {
    return internal::geometry_long(__int128_t(internal::lattice_steps(a, b)) + 1);
}

// 境界上の格子点数。空は 0、全点が同一直線上なら両端を結ぶ線分として扱う。
inline long boundary_lattice_points(const std::vector<Point>& poly) {
    int n = int(poly.size());
    if (n <= 1) return n;
    if (signed_area2(poly) == 0) {
        auto [a, b] = std::minmax_element(poly.begin(), poly.end());
        return segment_lattice_points(*a, *b);
    }
    __int128_t count = 0;
    for (int i = 0; i < n; ++i) count += internal::lattice_steps(poly[i], poly[i + 1 == n ? 0 : i + 1]);
    return internal::geometry_long(count);
}

// Pick の定理で境界を除いた内部の格子点数を求める。面積が 0 なら 0。
inline long interior_lattice_points(const std::vector<Point>& poly) {
    auto area2 = polygon_area2(poly);
    if (area2 == 0) return 0;
    return internal::geometry_long((area2 - boundary_lattice_points(poly)) / 2 + 1);
}
