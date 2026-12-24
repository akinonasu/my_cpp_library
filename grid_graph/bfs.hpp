#pragma once
#include <cassert>
#include <deque>
#include <vector>
#include "grid_base.hpp"
#include "path.hpp"

namespace internal {

// 単位重みでは発見時に距離が確定する。0-1 BFS では短縮時に再び deque に入れる。
template <int D, bool zero_one, bool bounded = false, class F>
Grid<int> grid_bfs_impl(int h, int w, const std::vector<GridPos>& starts, F step, bool filter_starts = false,
                        Grid<int>* parent = nullptr, GridPos goal = {-1, -1}, int max_dist = 0) {
    static_assert(!bounded || !zero_one);
    if constexpr (bounded) assert(max_dist >= 0);
    Grid<int> dist(h, w, -1);
    std::deque<GridPos> q;
    for (auto p : starts) {
        assert(dist.in(p));
        if (dist[p] == 0) continue;
        if constexpr (!zero_one) {
            if (filter_starts && !step(p.first, p.second)) continue;
        }
        dist[p] = 0;
        q.push_back(p);
    }
    while (!q.empty()) {
        auto p = q.front();
        q.pop_front();
        if (p == goal) break;
        // 単位重みの BFS では、この時点で上限以内の全距離が確定している。
        if constexpr (bounded) {
            if (dist[p] == max_dist) break;
        }
        for (auto to : dist.adj<D>(p)) {
            int cost = 1;
            if constexpr (zero_one) {
                cost = step(p.first, p.second, to.first, to.second);
                if (cost < 0) continue;
                assert(cost <= 1);
                if (dist[to] != -1 && dist[to] <= dist[p] + cost) continue;
            } else {
                if (dist[to] != -1 || !step(to.first, to.second)) continue;
            }
            dist[to] = dist[p] + cost;
            if (parent) (*parent)[to] = dist.id(p);
            if (cost == 0) q.push_front(to);
            else q.push_back(to);
        }
    }
    return dist;
}

}  // namespace internal

// 4 近傍の BFS。<8> なら斜めも許す。始点は盤内で距離 0、移動先は passable(r, c) で判定。
// 始点が空・未到達なら距離 -1。判定 O(1)、始点数 K として時間 O(HW+K)、空間 O(HW)。
template <int D = 4, class F>
Grid<int> grid_bfs(int h, int w, const std::vector<GridPos>& starts, F passable) {
    return internal::grid_bfs_impl<D, false>(h, w, starts, passable);
}

template <int D = 4, class F>
Grid<int> grid_bfs(int h, int w, GridPos start, F passable) {
    return grid_bfs<D>(h, w, std::vector<GridPos>{start}, passable);
}

template <int D = 4, class T, class F>
Grid<int> grid_bfs(const Grid<T>& g, const std::vector<GridPos>& starts, F passable) {
    return grid_bfs<D>(g.h(), g.w(), starts, passable);
}

template <int D = 4, class T, class F>
Grid<int> grid_bfs(const Grid<T>& g, GridPos start, F passable) {
    return grid_bfs<D>(g.h(), g.w(), start, passable);
}

// 文字盤面では wall を除いて移動する。壁上の始点は無視する。
template <int D = 4>
Grid<int> grid_bfs(const Grid<char>& g, const std::vector<GridPos>& starts, char wall = '#') {
    auto passable = [&](int r, int c) { return g(r, c) != wall; };
    return internal::grid_bfs_impl<D, false>(g.h(), g.w(), starts, passable, true);
}

template <int D = 4>
Grid<int> grid_bfs(const Grid<char>& g, GridPos start, char wall = '#') {
    return grid_bfs<D>(g, std::vector<GridPos>{start}, wall);
}

// 最短距離が max_dist 以下のマスだけを探索する単位重み BFS。max_dist >= 0、上限を超えるマス・未到達は -1。
// 単始点・多始点、4/8 近傍、壁・passable の扱いは grid_bfs と同じ。時間 O(HW+始点数)、空間 O(HW)。
// 距離が上限のマスから先は展開しないが、距離盤面の初期化には O(HW) かかる。
template <int D = 4, class F>
Grid<int> grid_bfs_within(int h, int w, const std::vector<GridPos>& starts, int max_dist, F passable) {
    return internal::grid_bfs_impl<D, false, true>(h, w, starts, passable, false, nullptr, {-1, -1}, max_dist);
}

template <int D = 4, class F>
Grid<int> grid_bfs_within(int h, int w, GridPos start, int max_dist, F passable) {
    return grid_bfs_within<D>(h, w, std::vector<GridPos>{start}, max_dist, passable);
}

template <int D = 4, class T, class F>
Grid<int> grid_bfs_within(const Grid<T>& g, const std::vector<GridPos>& starts, int max_dist, F passable) {
    return grid_bfs_within<D>(g.h(), g.w(), starts, max_dist, passable);
}

template <int D = 4, class T, class F>
Grid<int> grid_bfs_within(const Grid<T>& g, GridPos start, int max_dist, F passable) {
    return grid_bfs_within<D>(g.h(), g.w(), start, max_dist, passable);
}

template <int D = 4>
Grid<int> grid_bfs_within(const Grid<char>& g, const std::vector<GridPos>& starts, int max_dist, char wall = '#') {
    auto passable = [&](int r, int c) { return g(r, c) != wall; };
    return internal::grid_bfs_impl<D, false, true>(g.h(), g.w(), starts, passable, true, nullptr, {-1, -1}, max_dist);
}

template <int D = 4>
Grid<int> grid_bfs_within(const Grid<char>& g, GridPos start, int max_dist, char wall = '#') {
    return grid_bfs_within<D>(g, std::vector<GridPos>{start}, max_dist, wall);
}

// 最短経路を始点・終点込みで返す。両端は盤内。到達不能なら空、同じマスなら 1 要素。
// 判定は移動先に対して行う。文字盤面で両端の一方でも壁なら空。時間・空間 O(HW)。
template <int D = 4, class T, class F>
std::vector<GridPos> grid_bfs_path(const Grid<T>& g, GridPos start, GridPos goal, F passable) {
    Grid<int> parent(g.h(), g.w(), -1);
    internal::grid_bfs_impl<D, false>(g.h(), g.w(), {start}, passable, false, &parent, goal);
    return internal::grid_trace(parent, start, goal);
}

template <int D = 4>
std::vector<GridPos> grid_bfs_path(const Grid<char>& g, GridPos start, GridPos goal, char wall = '#') {
    if (g[start] == wall || g[goal] == wall) return {};
    return grid_bfs_path<D>(g, start, goal, [&](int r, int c) { return g(r, c) != wall; });
}

// 従来の 8 近傍 BFS。grid_bfs<8> と同じ。
inline Grid<int> grid_bfs8(const Grid<char>& g, const std::vector<GridPos>& starts, char wall = '#') {
    return grid_bfs<8>(g, starts, wall);
}

inline Grid<int> grid_bfs8(const Grid<char>& g, GridPos start, char wall = '#') {
    return grid_bfs<8>(g, start, wall);
}

template <class F>
Grid<int> grid_bfs8(int h, int w, const std::vector<GridPos>& starts, F passable) {
    return grid_bfs<8>(h, w, starts, passable);
}

template <class F>
Grid<int> grid_bfs8(int h, int w, GridPos start, F passable) {
    return grid_bfs<8>(h, w, start, passable);
}

template <class T, class F>
Grid<int> grid_bfs8(const Grid<T>& g, const std::vector<GridPos>& starts, F passable) {
    return grid_bfs<8>(g, starts, passable);
}

template <class T, class F>
Grid<int> grid_bfs8(const Grid<T>& g, GridPos start, F passable) {
    return grid_bfs<8>(g, start, passable);
}

// 4 近傍（<8> で 8 近傍）の 0-1 BFS。cost(r, c, nr, nc) は 0, 1 または負（移動不可）。
// 盤内の始点は距離 0。未到達は -1、経路は空。辺評価 O(1) なら時間 O(HW+始点数)、空間 O(HW)。
template <int D = 4, class F>
Grid<int> grid_01bfs(int h, int w, const std::vector<GridPos>& starts, F cost) {
    return internal::grid_bfs_impl<D, true>(h, w, starts, cost);
}

template <int D = 4, class F>
Grid<int> grid_01bfs(int h, int w, GridPos start, F cost) {
    return grid_01bfs<D>(h, w, std::vector<GridPos>{start}, cost);
}

template <int D = 4, class T, class F>
Grid<int> grid_01bfs(const Grid<T>& g, const std::vector<GridPos>& starts, F cost) {
    return grid_01bfs<D>(g.h(), g.w(), starts, cost);
}

template <int D = 4, class T, class F>
Grid<int> grid_01bfs(const Grid<T>& g, GridPos start, F cost) {
    return grid_01bfs<D>(g.h(), g.w(), start, cost);
}

template <int D = 4, class T, class F>
std::vector<GridPos> grid_01bfs_path(const Grid<T>& g, GridPos start, GridPos goal, F cost) {
    Grid<int> parent(g.h(), g.w(), -1);
    internal::grid_bfs_impl<D, true>(g.h(), g.w(), {start}, cost, false, &parent, goal);
    return internal::grid_trace(parent, start, goal);
}
