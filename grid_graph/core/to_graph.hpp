#pragma once
#include <utility>
#include <vector>
#include "grid_base.hpp"

// 4 近傍（<8> で 8 近傍）の有向隣接リスト。頂点番号は g.id(r, c)、壁も孤立点として残す。
// can_move(r, c, nr, nc) が真なら辺を張る。辺判定 O(1) なら時間・空間 O(HW)。
template <int D = 4, class T, class F>
std::vector<std::vector<int>> grid_to_graph(const Grid<T>& g, F can_move) {
    std::vector<std::vector<int>> graph(g.size());
    for (int i = 0; i < g.size(); ++i) {
        auto p = g.pos(i);
        for (auto [r, c] : g.template adj<D>(p)) {
            if (can_move(p.first, p.second, r, c)) graph[i].push_back(g.id(r, c));
        }
    }
    return graph;
}

template <int D = 4>
std::vector<std::vector<int>> grid_to_graph(const Grid<char>& g, char wall = '#') {
    return grid_to_graph<D>(g, [&](int r, int c, int nr, int nc) {
        return g(r, c) != wall && g(nr, nc) != wall;
    });
}

// 重み付き隣接リスト。cost(r, c, nr, nc) が負なら辺なし、非負なら {行き先, 重み} を追加。
// 近傍・頂点番号は grid_to_graph と同じ。辺評価 O(1) なら時間・空間 O(HW)。
template <int D = 4, class T, class F>
std::vector<std::vector<std::pair<int, long>>> grid_to_weighted_graph(const Grid<T>& g, F cost) {
    std::vector<std::vector<std::pair<int, long>>> graph(g.size());
    for (int i = 0; i < g.size(); ++i) {
        auto p = g.pos(i);
        for (auto [r, c] : g.template adj<D>(p)) {
            long weight = cost(p.first, p.second, r, c);
            if (weight >= 0) graph[i].emplace_back(g.id(r, c), weight);
        }
    }
    return graph;
}
