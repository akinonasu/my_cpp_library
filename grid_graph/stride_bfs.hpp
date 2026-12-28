#pragma once
#include <cassert>
#include <deque>
#include <vector>
#include "grid_base.hpp"
#include "neighbors.hpp"

enum class GridStrideDirections { orthogonal, diagonal, eight };

// 1 手で同じ方向に 1..max_stride マス進む最短手数。途中の通行不可マスも飛び越えない。
// max_stride >= 1、始点は盤内。通行不可の始点は無視し、未到達は -1。既定は上下左右。
// passable(r, c) は固定の通行可否を O(1) で判定する。時間 O(HW+始点数)、空間 O(HW)。
template <class F>
Grid<int> grid_stride_bfs(int h, int w, const std::vector<GridPos>& starts, int max_stride, F passable,
                          GridStrideDirections dirs = GridStrideDirections::orthogonal) {
    assert(max_stride >= 1);
    assert(dirs == GridStrideDirections::orthogonal || dirs == GridStrideDirections::diagonal || dirs == GridStrideDirections::eight);
    Grid<int> dist(h, w, -1);
    std::deque<GridPos> q;
    for (auto p : starts) {
        assert(dist.in(p));
        if (dist[p] == 0 || !passable(p.first, p.second)) continue;
        dist[p] = 0;
        q.push_back(p);
    }
    while (!q.empty()) {
        auto p = q.front();
        q.pop_front();
        int next_dist = dist[p] + 1;
        // 距離が小さい既訪問マスの先は、そのマスから同じ方向へ進めばよい。
        // next_dist の既訪問マスは通り抜ける（そこで止めると最短路を取りこぼす）。
        auto scan = [&](int dr, int dc) {
            auto [r, c] = p;
            for (int i = 0; i < max_stride; ++i) {
                r += dr;
                c += dc;
                if (!dist.in(r, c) || !passable(r, c)) break;
                int& d = dist(r, c);
                if (d != -1) {
                    if (d < next_dist) break;
                    continue;
                }
                d = next_dist;
                q.emplace_back(r, c);
            }
        };
        if (dirs != GridStrideDirections::diagonal) {
            for (int d = 0; d < 4; ++d) scan(dr4[d], dc4[d]);
        }
        if (dirs != GridStrideDirections::orthogonal) {
            for (int d = 0; d < 4; ++d) scan(dr_diag[d], dc_diag[d]);
        }
    }
    return dist;
}

template <class F>
Grid<int> grid_stride_bfs(int h, int w, GridPos start, int max_stride, F passable,
                          GridStrideDirections dirs = GridStrideDirections::orthogonal) {
    return grid_stride_bfs(h, w, std::vector<GridPos>{start}, max_stride, passable, dirs);
}

template <class T, class F>
Grid<int> grid_stride_bfs(const Grid<T>& g, const std::vector<GridPos>& starts, int max_stride, F passable,
                          GridStrideDirections dirs = GridStrideDirections::orthogonal) {
    return grid_stride_bfs(g.h(), g.w(), starts, max_stride, passable, dirs);
}

template <class T, class F>
Grid<int> grid_stride_bfs(const Grid<T>& g, GridPos start, int max_stride, F passable,
                          GridStrideDirections dirs = GridStrideDirections::orthogonal) {
    return grid_stride_bfs(g.h(), g.w(), start, max_stride, passable, dirs);
}

inline Grid<int> grid_stride_bfs(const Grid<char>& g, const std::vector<GridPos>& starts, int max_stride, char wall = '#',
                                 GridStrideDirections dirs = GridStrideDirections::orthogonal) {
    return grid_stride_bfs(g.h(), g.w(), starts, max_stride, [&](int r, int c) { return g(r, c) != wall; }, dirs);
}

inline Grid<int> grid_stride_bfs(const Grid<char>& g, GridPos start, int max_stride, char wall = '#',
                                 GridStrideDirections dirs = GridStrideDirections::orthogonal) {
    return grid_stride_bfs(g, std::vector<GridPos>{start}, max_stride, wall, dirs);
}
