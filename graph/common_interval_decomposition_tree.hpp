#pragma once
#include <numeric>
#include <vector>
#include "../data_structure/segtree/lazy_segtree.hpp"

// 順列 p の共通区間分解木。値の集合も連続する区間を共通区間と呼び、
// 他の共通区間と部分的にだけ重ならないもの（強区間）を包含関係で結ぶ。
// p は [0, n) の順列、n < 2^30。時間 O(n log(n+1))、空間 O(n)。空なら空配列。
// 頂点は子を左から訪ねる行きがけ順。根の親は -1。葉も linear とする。
struct CommonIntervalNode {
    int parent, l, r; // 親の頂点番号と、位置の半開区間 [l, r)
    bool linear;      // 連続する子の和が常に共通区間なら true、そうでなければ prime
};

inline std::vector<CommonIntervalNode> common_interval_decomposition_tree(const std::vector<int>& p) {
    int n = int(p.size());
    std::vector<CommonIntervalNode> nodes;
    nodes.reserve(2 * n);
    std::vector<int> roots, minima, maxima;
    // [l, i] での l + 最大値 - 最小値は i 以上で、等号成立が共通区間の条件。
    // 単調スタックから外れた極値の担当区間にだけ差分を加える。
    std::vector<long> initial(n);
    std::iota(initial.begin(), initial.end(), 0L);
    RangeAddMin<long> score(initial);
    for (int i = 0; i < n; ++i) {
        while (!minima.empty() && p[minima.back()] > p[i]) {
            int j = minima.back();
            minima.pop_back();
            score.apply(minima.empty() ? 0 : minima.back() + 1, j + 1, p[j] - p[i]);
        }
        minima.push_back(i);
        while (!maxima.empty() && p[maxima.back()] < p[i]) {
            int j = maxima.back();
            maxima.pop_back();
            score.apply(maxima.empty() ? 0 : maxima.back() + 1, j + 1, p[i] - p[j]);
        }
        maxima.push_back(i);

        roots.push_back(int(nodes.size()));
        nodes.push_back({-1, i, i + 1, true});
        while (roots.size() >= 2) {
            // 末尾の木を真に含む最短の共通区間を探す。
            int v = roots.back(), u = roots[int(roots.size()) - 2];
            int l = score.min_left(nodes[v].l, [i](long x) { return x > i; }) - 1;
            if (l < 0) break;
            if (nodes[u].l < l) {
                // 左隣の途中から始まるなら同じ向きの linear が続く。左隣を親に延長する。
                nodes[u].r = i + 1;
                nodes[v].parent = u;
                roots.pop_back();
                continue;
            }
            // もっと左の木の途中から始まることはない（その木との差を取ればさらに短くなる）。
            // 2 本なら linear、3 本以上なら内部にさらにまとめられる部分のない prime。
            bool linear = nodes[u].l == l;
            while (!roots.empty() && nodes[roots.back()].l >= l) {
                nodes[roots.back()].parent = int(nodes.size());
                roots.pop_back();
            }
            roots.push_back(int(nodes.size()));
            nodes.push_back({-1, l, i + 1, linear});
        }
    }

    // 同じ左端の頂点は後に作ったものほど大きい。左端ごとに逆順に置けば再帰なしで行きがけ順になる。
    int m = int(nodes.size());
    std::vector<int> end(n), id(m);
    for (auto node : nodes) ++end[node.l];
    std::partial_sum(end.begin(), end.end(), end.begin());
    for (int v = 0; v < m; ++v) id[v] = --end[nodes[v].l];
    std::vector<CommonIntervalNode> tree(m);
    for (int v = 0; v < m; ++v) {
        auto node = nodes[v];
        if (node.parent != -1) node.parent = id[node.parent];
        tree[id[v]] = node;
    }
    return tree;
}
