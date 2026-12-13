#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>
#include "../geometry.hpp"

// 単純多角形の頂点を周順に渡す。先頭の頂点を末尾に重ねない。
// 外積とその累積和は符号付き 128 bit に収まること。以下の操作は追加空間 O(1)。

// 符号付き面積の 2 倍。反時計回りが正。3 点未満なら 0。時間 O(n)。
inline __int128_t signed_area2(const std::vector<Point>& poly) {
    __int128_t sum = 0;
    for (int i = 2; i < int(poly.size()); ++i) sum += cross_wide(poly[0], poly[i - 1], poly[i]);
    return sum;
}

// 面積の 2 倍。結果は符号付き 128 bit に収まること。時間 O(n)。
inline __int128_t polygon_area2(const std::vector<Point>& poly) {
    auto s = signed_area2(poly);
    return s < 0 ? -s : s;
}

// 正の面積を持つ凸多角形か。strict が真なら一直線上に並ぶ連続 3 頂点も不可。時間 O(n)。
inline bool is_convex(const std::vector<Point>& poly, bool strict = false) {
    int n = int(poly.size()), sign = 0;
    if (n < 3) return false;
    for (int i = 0; i < n; ++i) {
        int d = orientation(poly[i == 0 ? n - 1 : i - 1], poly[i], poly[i + 1 == n ? 0 : i + 1]);
        if (d == 0) {
            if (strict) return false;
            continue;
        }
        if (sign && sign != d) return false;
        sign = d;
    }
    return sign != 0;
}

// 外部 0、境界 1、内部 2。空は常に外部、1 点・2 点は点・線分として扱う。時間 O(n)。
inline int point_in_polygon(const std::vector<Point>& poly, Point p) {
    int n = int(poly.size());
    bool inside = false;
    for (int i = 0; i < n; ++i) {
        Point a = poly[i], b = poly[i + 1 == n ? 0 : i + 1];
        if (on_segment(a, b, p)) return 1;
        if (a.y > b.y) std::swap(a, b);
        // 右向きの半直線との交差を数える。頂点は下端だけを含める。
        if (a.y <= p.y && p.y < b.y && orientation(a, b, p) > 0) inside = !inside;
    }
    return inside ? 2 : 0;
}

// 凸包の頂点列（辺の途中の点を含まない）に対する内外判定。時計回り・反時計回りとも可。
// convex_hull(points) の結果をそのまま渡せる。戻り値は point_in_polygon と同じ。時間 O(log(n+2))。
inline int point_in_convex_polygon(const std::vector<Point>& poly, Point p) {
    int n = int(poly.size());
    if (n < 3) return point_in_polygon(poly, p);
    Point a = poly[0];
    int sign = orientation(a, poly[1], poly.back());
    int left = sign * orientation(a, poly[1], p);
    int right = sign * orientation(a, poly.back(), p);
    if (left == 0) return on_segment(a, poly[1], p) ? 1 : 0;
    if (right == 0) return on_segment(a, poly.back(), p) ? 1 : 0;
    if (left < 0 || right > 0) return 0;
    int l = 1, r = n - 1;
    while (r - l > 1) {
        int m = l + (r - l) / 2;
        if (sign * orientation(a, poly[m], p) >= 0) l = m;
        else r = m;
    }
    return 1 + sign * orientation(poly[l], poly[r], p);
}
