#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <vector>
#include "../geometry.hpp"

// 凸多角形のうち、有向直線 a → b の左側にある部分の面積。3 頂点未満は 0。
// a != b。頂点は周順（時計回りも可）。各外積とその途中の積は符号付き 128 bit に収まること。
// 左右の判定は整数で正確、面積は long double による近似。時間 O(n)、追加空間 O(1)。
inline long double convex_cut_area(const std::vector<Point>& poly, Point a, Point b) {
    assert(a != b);
    int n = int(poly.size());
    if (n < 3) return 0;
    auto side = [&](Point p) { return static_cast<long double>(cross_wide(a, b, p)); };
    long double ans = 0, first = side(poly[0]), prev = side(poly[1]);
    for (int i = 2; i < n; ++i) {
        // 扇状に三角形へ分け、直線までの符号付き距離の比から残る面積を求める。
        long double cur = side(poly[i]);
        std::array<long double, 3> d{first, prev, cur};
        prev = cur;
        std::sort(d.begin(), d.end());
        auto [x, y, z] = d;
        if (z <= 0) continue;
        long double area = std::abs(static_cast<long double>(cross_wide(poly[0], poly[i - 1], poly[i]))) / 2;
        if (x >= 0)
            ans += area;
        else if (y <= 0)
            ans += area * (z / (z - x)) * (z / (z - y));
        else {
            // 左側が細いときも、全体から右側の面積を引くことによる桁落ちを避ける。
            long double u = y / (y - x), v = z / (z - x);
            ans += area * (u + v - u * v);
        }
    }
    return ans;
}
