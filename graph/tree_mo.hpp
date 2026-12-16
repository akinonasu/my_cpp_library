#pragma once
#include <cassert>
#include <utility>
#include <vector>
#include "../algorithm/mo.hpp"
#include "heavy_light_decomposition.hpp"

// 無向木の q 個のパス (u, v) について、両端を含む頂点集合を Mo 法で集計する。同じ頂点の指定も可。
// 各辺を両方向に記録し、2n と q は int に収まること。q = 0 なら空の木でもよく、何もしない。
// 空集合から add(v), remove(v) で順序に依存しない状態を更新し、report(元の質問番号) を各 1 回呼ぶ。
// 終了時に状態は戻さない。各操作が O(1) なら時間 O(n√q + q log(n+q+1))、追加空間 O(n+q)。
template <class Add, class Remove, class Report>
void tree_mo(const std::vector<std::vector<int>>& g, const std::vector<std::pair<int, int>>& queries, Add add, Remove remove, Report report) {
    if (queries.empty()) return;
    int n = int(g.size());
    HeavyLightDecomposition hld(n);
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) {
            if (u < v) hld.add_edge(u, v);
        }
    }
    hld.build();

    // 入退場を 1 回ずつ記録する。入場前の既訪問頂点のうち、祖先だけはまだ退場していない。
    std::vector<int> tour(2 * n), enter(n);
    for (int v = 0; v < n; ++v) {
        enter[v] = 2 * hld.index(v) - hld.depth(v);
        tour[enter[v]] = tour[enter[v] + 2 * hld.subtree_size(v) - 1] = v;
    }

    // 入場直後の接頭辞で出現回数が奇数の頂点は根からのパス。
    // 2 つの接頭辞の差では共通部分が消えるので、回答時だけ LCA を補う。
    std::vector<std::pair<int, int>> ranges;
    ranges.reserve(queries.size());
    for (auto [u, v] : queries) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        if (enter[u] > enter[v]) std::swap(u, v);
        ranges.emplace_back(enter[u] + 1, enter[v] + 1);
    }
    std::vector<char> active(n);
    auto toggle = [&](int i) {
        int v = tour[i];
        active[v] ^= 1;
        if (active[v]) {
            add(v);
        } else {
            remove(v);
        }
    };
    mo(2 * n, ranges, toggle, toggle, [&](int id) {
        auto [u, v] = queries[id];
        int w = hld.lca(u, v);
        add(w);
        report(id);
        remove(w);
    });
}
