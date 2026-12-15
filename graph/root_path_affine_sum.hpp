#pragma once
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>
#include "../data_structure/segtree/lazy_segtree.hpp"
#include "heavy_light_decomposition.hpp"

// 各頂点の値に、そこから固定根へ進む順で辺の関数 x ↦ b*x+c を適用した総和を保つ。
// 1 <= n < 2^30 の無向木。T は可換環で、更新後もすべての b で正しく割れること。
// 構築時間・空間 O(n)。頂点・辺の代入は O(log(n+1))、辺はさらに除算 1 回。総和は O(1)。
template <class T>
struct RootPathAffineSum {
    struct Edge {
        int u, v;
        T b, c;
    };

    RootPathAffineSum(const std::vector<T>& values, const std::vector<Edge>& edges, int root = 0)
        : values_(values), edges_(edges), in_(values.size()), out_(values.size()) {
        int n = int(values.size());
        assert(0 <= root && root < n && int(edges.size()) == n - 1);
        HeavyLightDecomposition hld(n);
        for (auto e : edges_) hld.add_edge(e.u, e.v);
        hld.build(root);

        // 各辺の定数項は子の部分木の全頂点から 1 回ずつ届く。親の値にまとめて足す。
        std::vector<Node> nodes(n);
        std::vector<int> parent(n);
        for (int v = 0; v < n; ++v) {
            in_[v] = hld.subtree_l(v);
            out_[v] = hld.subtree_r(v);
            nodes[in_[v]] = {values[v], 1};
        }
        for (auto& [u, v, b, c] : edges_) {
            if (hld.parent(u) == v) std::swap(u, v);
            parent[in_[v]] = in_[u];
            nodes[in_[v]].weight = b;
            nodes[in_[u]].sum += c * (out_[v] - in_[v]);
        }
        // 親が必ず先に来る。各値の重みは根までの傾きの積。
        for (int i = 1; i < n; ++i) {
            nodes[i].weight *= nodes[parent[i]].weight;
            nodes[i].sum *= nodes[i].weight;
        }
        seg_ = Seg(nodes);
    }

    void set_vertex(int v, T x) {
        assert(0 <= v && v < int(values_.size()));
        seg_.apply(in_[v], {1, x - values_[v]});
        values_[v] = x;
    }

    // i は構築時の辺配列の添字。傾きの変更は子の部分木だけに掛かる。
    void set_edge(int i, T b, T c) {
        assert(0 <= i && i < int(edges_.size()));
        auto& e = edges_[i];
        int l = in_[e.v], r = out_[e.v];
        seg_.apply(l, r, {b / e.b, 0});
        seg_.apply(in_[e.u], {1, (c - e.c) * (r - l)});
        e.b = b;
        e.c = c;
    }

    T sum() const { return seg_.all_prod().sum; }

    void dump() const {
#ifdef LOCAL
        std::cerr << "values:";
        for (auto x : values_) std::cerr << ' ' << x;
        std::cerr << "\nedges:";
        for (auto e : edges_) std::cerr << " (" << e.u << ',' << e.v << ',' << e.b << ',' << e.c << ')';
        std::cerr << "\nsum: " << sum() << '\n';
#endif
    }

   private:
    struct Node {
        T sum, weight;
    };
    // 重みを ratio 倍、重みを掛ける前の値を add だけ増やす。両操作は可換。
    struct Change {
        T ratio, add;
    };
    static Node merge(Node x, Node y) { return {x.sum + y.sum, x.weight + y.weight}; }
    static Node empty() { return {0, 0}; }
    static Node apply(Change f, Node x) { return {f.ratio * (x.sum + x.weight * f.add), f.ratio * x.weight}; }
    static Change compose(Change f, Change g) { return {f.ratio * g.ratio, f.add + g.add}; }
    static Change id() { return {1, 0}; }
    using Seg = LazySegTree<Node, merge, empty, Change, apply, compose, id>;

    std::vector<T> values_;
    std::vector<Edge> edges_;
    std::vector<int> in_, out_;
    Seg seg_;
};
