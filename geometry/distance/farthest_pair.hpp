#pragma once
#include <cstdint>
#include <utility>
#include <vector>
#include "../convex/convex_hull.hpp"

namespace internal {

// 凸包の各辺に対して最も遠い頂点を反時計回りまたは時計回りに進める。
template <class F>
std::pair<int, int> calipers_pair(const std::vector<Point>& points, int n, F index) {
    if (n < 2) return {-1, -1};
    std::pair<int, int> ans{-1, -1};
    __int128_t best = -1;
    auto check = [&](int i, int j) {
        int a = index(i), b = index(j);
        if (a > b) std::swap(a, b);
        auto d = squared_distance(points[a], points[b]);
        if (d > best || (d == best && std::pair{a, b} < ans)) {
            best = d;
            ans = {a, b};
        }
    };
    if (n == 2) {
        check(0, 1);
        return ans;
    }
    auto next = [n](int i) { return i + 1 == n ? 0 : i + 1; };
    int j = 1;
    for (int i = 0; i < n; ++i) {
        int k = next(i);
        auto height = [&](int v) {
            auto d = cross_wide(points[index(i)], points[index(k)], points[index(v)]);
            return d < 0 ? -d : d;
        };
        while (height(j) < height(next(j))) j = next(j);
        check(i, j);
        check(k, j);
        // 対辺が平行なら両端が候補になる。
        if (height(j) == height(next(j))) {
            check(i, next(j));
            check(k, next(j));
        }
    }
    return ans;
}

}  // namespace internal

// 凸多角形の直径を与える頂点の添字 {i, j}（i < j）。同距離なら辞書順最小、2 点未満なら {-1, -1}。
// 重複や辺の途中の点を含まない周順の頂点列を渡す。時計回り・反時計回りとも可。
// 外積の絶対値と距離の二乗は符号付き 128 bit に収まること。回転キャリパー法で時間 O(n)、追加空間 O(1)。
inline std::pair<int, int> convex_diameter(const std::vector<Point>& hull) {
    return internal::calipers_pair(hull, int(hull.size()), [](int i) { return i; });
}

// 任意の点列から最遠点対を求める。戻り値は元の添字で、同距離・点数不足の扱いは上と同じ。
// 重複点も可。時間 O(n log(n+1))、追加空間 O(n)。
inline std::pair<int, int> farthest_pair(const std::vector<Point>& points) {
    if (points.size() < 2) return {-1, -1};
    auto ids = convex_hull_indices(points);
    if (ids.size() == 1) return {0, 1};
    return internal::calipers_pair(points, int(ids.size()), [&](int i) { return ids[i]; });
}
