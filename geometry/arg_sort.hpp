#pragma once
#include <algorithm>
#include <numeric>
#include <vector>
#include "geometry.hpp"

// 原点を先頭とし、正の x 軸から反時計回りに偏角 [0, 2π) の昇順で比較する。
// 同じ向きなら原点に近い順。外積は符号付き 128 bit に収まること。時間・空間 O(1)。
struct ArgLess {
    bool operator()(Point a, Point b) const {
        if (a == Point{} || b == Point{}) return a == Point{} && b != Point{};
        auto lower = [](Point p) { return p.y < 0 || (p.y == 0 && p.x < 0); };
        if (lower(a) != lower(b)) return lower(a) < lower(b);
        auto det = cross_wide(a, b);
        if (det != 0) return det > 0;
        return a < Point{} ? b < a : a < b;
    }
};

// 偏角順の元の添字を返す。同一点は入力順。時間 O(n log(n+1))、追加空間 O(n)。
inline std::vector<int> arg_sort_indices(const std::vector<Point>& points) {
    std::vector<int> order(points.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        return points[i] == points[j] ? i < j : ArgLess{}(points[i], points[j]);
    });
    return order;
}

// 偏角順に並べた点列を返す。時間 O(n log(n+1))、追加空間 O(n)。
inline std::vector<Point> arg_sort(const std::vector<Point>& points) {
    auto res = points;
    std::sort(res.begin(), res.end(), ArgLess{});
    return res;
}
