#pragma once
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>
#include "heavy_light_decomposition.hpp"

// 各頂点から指定した根まで、辺の関数 x ↦ b*x+c を進む順に適用した値の総和を求める。
// n >= 1 の無向木。T は可換環。除算は使わないので傾き 0 も可。
// 構築 O(n log(n+1))、頂点・辺の代入と総和の取得は各 O(log(n+1))、空間 O(n)。
template <class T>
struct TreePathAffineSum {
    struct Edge {
        int u, v;
        T b, c;
    };

    TreePathAffineSum(const std::vector<T>& values, const std::vector<Edge>& edges)
        : values_(values), child_(edges.size()), nodes_(values.size()) {
        int n = int(values.size());
        assert(n > 0 && int(edges.size()) == n - 1);
        HeavyLightDecomposition hld(n);
        for (auto e : edges) hld.add_edge(e.u, e.v);
        hld.build(0);

        std::vector<int> order(n);
        for (int v = 0; v < n; ++v) {
            order[hld.index(v)] = v;
            nodes_[v].size = hld.subtree_size(v);
            nodes_[v].light = values[v];
        }
        for (int i = 0; i < n - 1; ++i) {
            auto [u, v, b, c] = edges[i];
            int w = child_[i] = hld.edge_to_child(u, v);
            nodes_[w].b = b;
            nodes_[w].c = c;
        }

        // 重い辺は親子が連続する。下の列から作り、軽い辺でつながる親に総和を渡す。
        for (int r = n; r > 0;) {
            int l = r - 1;
            while (l > 0 && hld.parent(order[l]) == order[l - 1]) --l;
            int p = hld.parent(order[l]);
            int top = build(order, l, r, 0, p);
            if (p != -1) nodes_[p].light += nodes_[top].path.up;
            r = l;
        }
    }

    void set_vertex(int v, T x) {
        assert(0 <= v && v < int(values_.size()));
        nodes_[v].light += x - values_[v];
        values_[v] = x;
        update(v);
    }

    // i は構築時の辺配列の添字。
    void set_edge(int i, T b, T c) {
        assert(0 <= i && i < int(child_.size()));
        int v = child_[i];
        nodes_[v].b = b;
        nodes_[v].c = c;
        update(v);
    }

    T sum(int root) const {
        assert(0 <= root && root < int(values_.size()));
        auto [above, below] = outside(root);
        const auto& x = nodes_[root];
        return single(x).descend(path(x.left).descend(above)) + path(x.right).ascend(below);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "values:";
        for (auto x : values_) std::cerr << ' ' << x;
        std::cerr << "\nedges (child,b,c):";
        for (int v : child_) std::cerr << " (" << v << ',' << nodes_[v].b << ',' << nodes_[v].c << ')';
        std::cerr << '\n';
#endif
    }

   private:
    // 重い辺で結んだ列の区間。外側から届いた総和を反対端へ送る写像を両向きに持つ。
    struct Path {
        T b = 1, up = 0, down = 0;
        T ascend(T x) const { return b * x + up; }
        T descend(T x) const { return b * x + down; }
    };
    static Path join(Path a, Path b) {
        return {a.b * b.b, a.ascend(b.up), b.descend(a.down)};
    }

    struct Node {
        int parent = -1, left = -1, right = -1, size = 1;
        T b = 1, c = 0, light = 0; // 親辺の係数と、自身・軽い子の寄与の和
        Path path;
    };
    std::vector<T> values_;
    std::vector<int> child_;
    std::vector<Node> nodes_;

    Path path(int v) const { return v == -1 ? Path{} : nodes_[v].path; }

    // 上るときは自身を加えてから親辺を渡り、下るときは逆。定数項は渡る頂点数だけ足す。
    Path single(const Node& x) const {
        return {x.b, x.b * x.light + x.c * x.size, x.light + x.c * (int(values_.size()) - x.size)};
    }

    void pull(Node& x) {
        x.path = join(join(path(x.left), single(x)), path(x.right));
    }

    // 各頂点を「自身 + 軽い子の部分木サイズの和」で重み付けし、重みの中央値で分ける。
    // 区間の重みは先頭の部分木サイズから直後のサイズ after を引いたもの。
    // 左右へ進むたびに重みは半分以下。列を移る軽い辺も O(log n) 本で、全体の高さは O(log n)。
    int build(const std::vector<int>& order, int l, int r, int after, int parent) {
        if (l == r) return -1;
        int target = after + (nodes_[order[l]].size - after) / 2;
        int m = l, hi = r;
        while (m + 1 < hi) {
            int i = m + (hi - m) / 2;
            if (nodes_[order[i]].size > target)
                m = i;
            else
                hi = i;
        }
        int v = order[m];
        auto& x = nodes_[v];
        x.parent = parent;
        x.left = build(order, l, m, x.size, v);
        x.right = build(order, m + 1, r, after, v);
        pull(x);
        return v;
    }

    void update(int v) {
        while (v != -1) {
            auto& x = nodes_[v];
            T old = x.path.up;
            pull(x);
            int p = x.parent;
            if (p != -1 && nodes_[p].left != v && nodes_[p].right != v)
                nodes_[p].light += x.path.up - old;
            v = p;
        }
    }

    // v の管理区間に上端・下端の外から届く総和を、補助木の根から順に求める。
    std::pair<T, T> outside(int v) const {
        int p = nodes_[v].parent;
        if (p == -1) return {0, 0};
        auto [above, below] = outside(p);
        const auto& x = nodes_[p];
        if (x.left == v) return {above, single(x).ascend(path(x.right).ascend(below))};
        T down = single(x).descend(path(x.left).descend(above));
        if (x.right == v) return {down, below};
        // 別の列へ移るときは、親での総和からその列自身の寄与を除く。
        return {down + path(x.right).ascend(below) - nodes_[v].path.up, 0};
    }
};
