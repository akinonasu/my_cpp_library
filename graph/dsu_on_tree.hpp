#pragma once
#include <vector>
#include "heavy_light_decomposition.hpp"

// DSU on Tree (Sack)。root を根とし、各頂点 v の部分木だけを集計した状態で report(v) を 1 回ずつ呼ぶ。
// g は各辺を両向きに記録した連結な無向木。空なら何もしない。空でなければ 0 <= root < n。
// 空集合から add(v), remove(v) で順序に依存しない集計を更新する。削除は空になるまで続き、終了時も空。
// 非再帰。各操作が O(1) なら時間 O(n log(n+1))、追加空間 O(n)。
template <class Add, class Remove, class Report>
void dsu_on_tree(const std::vector<std::vector<int>>& g, Add add, Remove remove, Report report, int root = 0) {
    int n = int(g.size());
    if (n == 0) return;
    HeavyLightDecomposition hld(n);
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) {
            if (u < v) hld.add_edge(u, v);
        }
    }
    hld.build(root);
    std::vector<int> order(n);
    for (int v = 0; v < n; ++v) order[hld.index(v)] = v;

    // 重い子を先に並べた順序を逆にたどる。[i+1, r) に重い子の部分木だけが残っている。
    int r = n;
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        add(v);
        while (r < hld.subtree_r(v)) add(order[r++]);
        report(v);

        // 重い子なら直前が親なので集計を渡す。軽い子と根では [i, r) を全て消す。
        if (i == 0 || order[i - 1] != hld.parent(v)) {
            while (r > i) remove(order[--r]);
        }
    }
}
