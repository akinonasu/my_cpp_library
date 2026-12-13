#pragma once
#include <cassert>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>
#include "../core/grid_base.hpp"
#include "path.hpp"

namespace internal {

template <int D, class F>
Grid<long> grid_dijkstra_impl(int h, int w, const std::vector<GridPos>& starts, F cost,
                              Grid<int>* parent = nullptr, GridPos goal = {-1, -1}) {
    Grid<long> dist(h, w, -1);
    using State = std::pair<long, GridPos>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> q;
    for (auto p : starts) {
        assert(dist.in(p));
        if (dist[p] == 0) continue;
        dist[p] = 0;
        q.emplace(0, p);
    }
    while (!q.empty()) {
        auto [d, p] = q.top();
        q.pop();
        if (d != dist[p]) continue;
        if (p == goal) break;
        for (auto to : dist.adj<D>(p)) {
            long weight = cost(p.first, p.second, to.first, to.second);
            if (weight < 0 || weight > std::numeric_limits<long>::max() - d) continue;
            long nd = d + weight;
            if (dist[to] != -1 && dist[to] <= nd) continue;
            dist[to] = nd;
            if (parent) (*parent)[to] = dist.id(p);
            q.emplace(nd, to);
        }
    }
    return dist;
}

}  // namespace internal

// 4 近傍（<8> で 8 近傍）の Dijkstra 法。cost(r, c, nr, nc) は long、負なら移動不可。
// 始点・終点は盤内。有限の最短距離は long に収まること。始点は 0、未到達は -1、経路は空。
// 辺評価 O(1) なら時間 O(HW log(HW+2) + 始点数)、空間 O(HW)。
template <int D = 4, class F>
Grid<long> grid_dijkstra(int h, int w, const std::vector<GridPos>& starts, F cost) {
    return internal::grid_dijkstra_impl<D>(h, w, starts, cost);
}

template <int D = 4, class F>
Grid<long> grid_dijkstra(int h, int w, GridPos start, F cost) {
    return grid_dijkstra<D>(h, w, std::vector<GridPos>{start}, cost);
}

template <int D = 4, class T, class F>
Grid<long> grid_dijkstra(const Grid<T>& g, const std::vector<GridPos>& starts, F cost) {
    return grid_dijkstra<D>(g.h(), g.w(), starts, cost);
}

template <int D = 4, class T, class F>
Grid<long> grid_dijkstra(const Grid<T>& g, GridPos start, F cost) {
    return grid_dijkstra<D>(g.h(), g.w(), start, cost);
}

template <int D = 4, class T, class F>
std::vector<GridPos> grid_dijkstra_path(const Grid<T>& g, GridPos start, GridPos goal, F cost) {
    Grid<int> parent(g.h(), g.w(), -1);
    internal::grid_dijkstra_impl<D>(g.h(), g.w(), {start}, cost, &parent, goal);
    return internal::grid_trace(parent, start, goal);
}
