#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>
#include "../../data_structure/unionfind/unionfind.hpp"
#include "../connectivity/lowlink.hpp"

// 無向グラフの各辺 {u, v, cost} が最小全域森に使われるかを入力順に返す。
// None: 使われない、Some: 一部で使われる、All: 必ず使われる。非連結・負辺・多重辺・自己ループも可。
// 頂点数 n、辺数 m は int に収まること。空なら空配列。時間 O(n+m log(m+2))、追加空間 O(n+m)。
enum class MsfEdge { None,
                     Some,
                     All };

inline std::vector<MsfEdge> classify_msf_edges(int n, const std::vector<std::tuple<int, int, long>>& edges) {
    assert(n >= 0);
    int m = int(edges.size());
    auto cost = [&](int i) { return std::get<2>(edges[i]); };
    std::vector<int> order(m), id(n, -1);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) { return cost(i) < cost(j); });

    UnionFind uf(n);
    std::vector<MsfEdge> ans(m, MsfEdge::None);
    for (int l = 0, r; l < m; l = r) {
        r = l + 1;
        while (r < m && cost(order[r]) == cost(order[l])) ++r;
        if (r == l + 1) {
            auto [u, v, w] = edges[order[l]];
            if (uf.merge(u, v)) ans[order[l]] = MsfEdge::All;
            continue;
        }
        // より軽い辺の連結成分を縮約する。同じ重さの辺で現れる成分だけに番号を振る。
        std::vector<std::vector<int>> g;
        auto index = [&](int x) {
            if (id[x] == -1) {
                id[x] = int(g.size());
                g.emplace_back();
            }
            return id[x];
        };
        for (int i = l; i < r; ++i) {
            auto [u, v, w] = edges[order[i]];
            int x = uf.leader(u), y = uf.leader(v);
            if (x == y) continue;
            int a = index(x), b = index(y);
            g[a].push_back(b);
            g[b].push_back(a);
        }

        // 成分内の辺は使えない。縮約後の橋は必須で、残る辺は同じ重さの辺と交換できる。
        auto component = lowlink(g).component;
        for (int i = l; i < r; ++i) {
            auto [u, v, w] = edges[order[i]];
            int x = uf.leader(u), y = uf.leader(v);
            if (x != y) ans[order[i]] = component[id[x]] == component[id[y]] ? MsfEdge::Some : MsfEdge::All;
        }
        for (int i = l; i < r; ++i) {
            auto [u, v, w] = edges[order[i]];
            id[uf.leader(u)] = id[uf.leader(v)] = -1;
            uf.merge(u, v);
        }
    }
    return ans;
}

// 隣接リスト版は各辺を両端に 1 回ずつ記録する。頂点番号順・各行の記録順に小さい端点側だけを数え、
// 自己ループは各行で 1, 3, 5, ... 番目に現れるものを数える。
inline std::vector<MsfEdge> classify_msf_edges(const std::vector<std::vector<std::pair<int, long>>>& g) {
    std::vector<std::tuple<int, int, long>> edges;
    for (int v = 0; v < int(g.size()); ++v) {
        int loops = 0;
        for (auto [u, w] : g[v]) {
            assert(0 <= u && u < int(g.size()));
            if (v < u || (v == u && ++loops % 2)) edges.emplace_back(v, u, w);
        }
        assert(loops % 2 == 0);
    }
    return classify_msf_edges(int(g.size()), edges);
}
