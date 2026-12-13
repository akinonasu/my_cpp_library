#pragma once
#include <algorithm>
#include <numeric>
#include <vector>
#include "../geometry.hpp"

// 凸包の頂点の元の添字を、辞書順最小の点から反時計回りに返す。始点は末尾に含めない。
// 重複点は最小の添字だけを残す。keep_collinear が真なら辺上の点も残す。
// 全点が同一直線上なら両端のみ（真なら全点を辞書順）。空・1 点も可。
// 3 点の外積は符号付き 128 bit に収まること。時間 O(n log(n+1))、追加空間 O(n)。
inline std::vector<int> convex_hull_indices(const std::vector<Point>& points, bool keep_collinear = false) {
    std::vector<int> order(points.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        return points[i] == points[j] ? i < j : points[i] < points[j];
    });
    auto same = [&](int i, int j) { return points[i] == points[j]; };
    order.erase(std::unique(order.begin(), order.end(), same), order.end());
    int n = int(order.size());
    if (n <= 2) return order;

    auto chain = [&](int start, int step) {
        std::vector<int> res;
        for (int i = start; 0 <= i && i < n; i += step) {
            int v = order[i];
            while (res.size() >= 2) {
                int u = res[int(res.size()) - 2];
                int dir = orientation(points[u], points[res.back()], points[v]);
                if (dir > 0 || (dir == 0 && keep_collinear)) break;
                res.pop_back();
            }
            res.push_back(v);
        }
        return res;
    };
    auto lower = chain(0, 1);
    auto upper = chain(n - 1, -1);
    if (int(lower.size()) == n && int(upper.size()) == n) return order;
    lower.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end() - 1);
    return lower;
}

// 同じ条件・計算量で頂点列を返す。
inline std::vector<Point> convex_hull(const std::vector<Point>& points, bool keep_collinear = false) {
    auto ids = convex_hull_indices(points, keep_collinear);
    std::vector<Point> hull;
    hull.reserve(ids.size());
    for (int i : ids) hull.push_back(points[i]);
    return hull;
}
