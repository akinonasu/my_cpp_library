#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>
#include "../data_structure/unionfind/unionfind.hpp"

// 空きマスの連結成分ごとのマス数と、盤面の外周に接するかどうか。
struct SparseGridComponent {
    __int128_t area;
    bool touches_boundary;
};

// [0,h) × [0,w) から壁を除いた 4 近傍（<8> で 8 近傍）の連結成分を行優先の初出順に返す。
// h,w は非負。壁 B 個は盤内の (行, 列)（int または long、重複可）で、3B+1 は int に収まること。
// 空きマスがなければ空。時間 O((B+1) log(B+2))、追加空間 O(B+1)。
template <int D = 4, class T = long>
std::vector<SparseGridComponent> sparse_grid_components(long h, long w, const std::vector<std::pair<T, T>>& walls) {
    static_assert(D == 4 || D == 8);
    assert(h >= 0 && w >= 0 && walls.size() <= (std::numeric_limits<int>::max() - 1) / 3);
    if (h == 0 || w == 0) return {};
    auto sorted = walls;
    std::sort(sorted.begin(), sorted.end());
    int m = int(sorted.size());

    // 壁のある行は横の空き区間ごとに、壁のない連続した行はまとめて 1 長方形にする。
    struct Rect {
        long top, bottom, l, r;
    };
    std::vector<Rect> rects;
    long top = 0;
    for (int i = 0; i < m;) {
        long row = sorted[i].first;
        assert(0 <= row && row < h);
        if (top < row) rects.push_back({top, row, 0, w});
        long l = 0;
        while (i < m && sorted[i].first == row) {
            long c = sorted[i++].second;
            assert(0 <= c && c < w);
            if (l < c) rects.push_back({row, row + 1, l, c});
            l = c + 1;
        }
        if (l < w) rects.push_back({row, row + 1, l, w});
        top = row + 1;
    }
    if (top < h) rects.push_back({top, h, 0, w});

    // 下辺と上辺はいずれも (行, 列) 順。同じ境界上の重なりを尺取りで列挙する。
    int n = int(rects.size());
    UnionFind uf(n);
    for (int i = 0, j = 0; i < n && j < n;) {
        const auto& a = rects[i];
        const auto& b = rects[j];
        if (a.bottom < b.top) {
            ++i;
        } else if (a.bottom > b.top) {
            ++j;
        } else {
            long l = std::max(a.l, b.l), r = std::min(a.r, b.r);
            if (l < r || (D == 8 && l == r)) uf.merge(i, j);
            if (a.r <= b.r) ++i;
            if (b.r <= a.r) ++j;
        }
    }

    std::vector<int> id(n, -1);
    std::vector<SparseGridComponent> res;
    res.reserve(uf.count());
    for (int i = 0; i < n; ++i) {
        int root = uf.leader(i);
        if (id[root] == -1) {
            id[root] = int(res.size());
            res.push_back({0, false});
        }
        auto& part = res[id[root]];
        auto [u, d, l, r] = rects[i];
        part.area += __int128_t(d - u) * (r - l);
        if (u == 0 || d == h || l == 0 || r == w) part.touches_boundary = true;
    }
    return res;
}
