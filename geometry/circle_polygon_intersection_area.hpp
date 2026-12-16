#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <vector>
#include "geometry.hpp"
#include "polygon.hpp"

// 単純多角形と中心 center、半径 r の円盤の共通面積。凹・時計回りも可。頂点は周順。
// 各座標の絶対値と r は 10^9 以下。3 頂点未満・半径 0 なら 0。長さ 0 の辺は無視する。
// long double による近似。極端に細い領域では相対誤差に注意。時間 O(n)、追加空間 O(1)。
inline long double circle_polygon_intersection_area(const std::vector<Point>& poly, Point center, long double r) {
    assert(0 <= r && r <= 1'000'000'000);
    int n = int(poly.size());
    if (n < 3 || r == 0) return 0;
    long double r2 = r * r;
    bool contained = true, near = false;
    for (Point p : poly) {
        long double d2 = squared_distance(p, center);
        if (d2 > r2) contained = false;
        if (d2 < r2 / 4) near = true;
    }
    if (contained) return polygon_area2(poly) / 2.L;

    // 各辺の円内部分は三角形、円外部分は扇形の符号付き面積を足す。
    // 中心が外部なら全辺の偏角変化の和は 0。頂点が中心から遠いときは
    // 全辺の扇形を先に差し引き、円内部分の補正だけを足して小さな重なりを保つ。
    bool subtract = !near && point_in_polygon(poly, center) == 0;
    long k = std::llround(r);
    long double sum = 0;
    for (int i = 0; i < n; ++i) {
        Point a = poly[i] - center, b = poly[i + 1 == n ? 0 : i + 1] - center;
        auto h = cross_wide(a, b);
        if (h == 0) continue;
        // 辺上の点 x を t = dot(x,d) で表すと |x|^2 = (t^2 + h^2) / s。
        // 判別式の整数部分を先に計算し、大きな円への接線付近での桁落ちを抑える。
        Point d = b - a;
        auto s = dot_wide(d, d);
        long double det = (s * k * k - h * h) + s * (r - k) * (r + k);
        long double u = dot_wide(a, d), v = dot_wide(b, d);
        long double t = std::sqrt(std::max(0.L, det));
        long double l = std::max(u, -t), z = std::min(v, t);
        auto angle = [&](long double x, long double y) {
            return std::atan2(h * (y - x), h * h + x * y);
        };
        if (l >= z) {
            if (!subtract) sum += r2 * angle(u, v);
        } else if (!subtract) {
            sum += h * (z - l) / s + r2 * (angle(u, l) + angle(z, v));
        } else if (std::abs(h * (z - l)) < 0.001L * (h * h + l * z)) {
            // 偏角が小さいときは三角形と扇形を直接引かず、p - atan(p) を展開する。
            long double p = h * (z - l) / (h * h + l * z);
            long double q = p * p;
            sum += p * ((l * z - det) / s + r2 * q * (1.L / 3 - q / 5 + q * q / 7));
        } else {
            sum += std::fma(-r2, angle(l, z), h * (z - l) / s);
        }
    }
    return std::abs(sum) / 2;
}
