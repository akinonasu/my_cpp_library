#pragma once
#include <cassert>
#ifdef LOCAL
#include <iostream>
#endif
#include <utility>
#include <vector>

// 頂点に値を持つ動的な森。op は結合的、e() は単位元。可換性は不要。
// prod(u, v) は同じ木の頂点 u から v まで、両端を含む順序付きの積。
// 孤立点からの構築・空間 O(n)、get は O(1)、辺の追加・削除、連結判定、点更新、パス積は償却 O(log n)。
// 初期辺がある場合は無向森の隣接リストと頂点値を渡す。各辺を両端に 1 回ずつ記録する。構築 O(n log(n+2))。
template <class S, auto op, auto e>
struct LinkCutTree {
    explicit LinkCutTree(int n) {
        assert(n >= 0);
        nodes_.assign(n, Node(e()));
    }

    explicit LinkCutTree(const std::vector<S>& a) {
        nodes_.reserve(a.size());
        for (const auto& x : a) nodes_.emplace_back(x);
    }

    LinkCutTree(const std::vector<std::vector<int>>& g, const std::vector<S>& a) : LinkCutTree(a) {
        assert(g.size() == a.size());
        for (int u = 0; u < int(g.size()); ++u)
            for (int v : g[u])
                if (u < v) link(u, v);
    }

    S get(int v) const {
        assert(0 <= v && v < int(nodes_.size()));
        return nodes_[v].value;
    }

    void set(int v, const S& x) {
        access(v);
        nodes_[v].value = x;
        pull(v);
    }

    bool same(int u, int v) {
        expose(u, v);
        // 連結なら u は v を根とする補助木に入る。非連結なら u は親を持たないまま。
        return u == v || nodes_[u].parent != -1;
    }

    // 既に連結なら変更せず false。
    bool link(int u, int v) {
        if (same(u, v)) return false;
        nodes_[u].parent = v;
        return true;
    }

    // 辺 {u, v} がなければ変更せず false。
    bool cut(int u, int v) {
        expose(u, v);
        if (nodes_[v].child[0] != u || nodes_[u].child[1] != -1) return false;
        nodes_[v].child[0] = nodes_[u].parent = -1;
        pull(v);
        return true;
    }

    S prod(int u, int v) {
        expose(u, v);
        assert(u == v || nodes_[u].parent != -1);
        return nodes_[v].forward;
    }

    void dump() const {
#ifdef LOCAL
        if constexpr (requires(const S& x) { std::cerr << x; }) {
            std::cerr << '[';
            for (int i = 0; i < int(nodes_.size()); ++i) {
                if (i) std::cerr << ' ';
                std::cerr << get(i);
            }
            std::cerr << "]\n";
        } else {
            std::cerr << "size = " << nodes_.size() << '\n';
        }
#endif
    }

   private:
    struct Node {
        int child[2] = {-1, -1}, parent = -1;
        bool reversed = false;
        S value, forward, backward;
        explicit Node(const S& x) : value(x), forward(x), backward(x) {}
    };
    std::vector<Node> nodes_;
    std::vector<int> stack_;

    // 補助木の根だけは parent が補助木の外の親を指すことがある。
    bool is_root(int x) const {
        int p = nodes_[x].parent;
        return p == -1 || (nodes_[p].child[0] != x && nodes_[p].child[1] != x);
    }

    void pull(int x) {
        auto& t = nodes_[x];
        int l = t.child[0], r = t.child[1];
        t.forward = l == -1 ? t.value : op(nodes_[l].forward, t.value);
        if (r != -1) t.forward = op(t.forward, nodes_[r].forward);
        t.backward = r == -1 ? t.value : op(nodes_[r].backward, t.value);
        if (l != -1) t.backward = op(t.backward, nodes_[l].backward);
    }

    void flip(int x) {
        if (x == -1) return;
        auto& t = nodes_[x];
        std::swap(t.child[0], t.child[1]);
        std::swap(t.forward, t.backward);
        t.reversed = !t.reversed;
    }

    void push(int x) {
        auto& t = nodes_[x];
        if (!t.reversed) return;
        flip(t.child[0]);
        flip(t.child[1]);
        t.reversed = false;
    }

    void rotate(int x) {
        int p = nodes_[x].parent, g = nodes_[p].parent;
        int d = nodes_[p].child[1] == x, b = nodes_[x].child[d ^ 1];
        if (!is_root(p)) nodes_[g].child[nodes_[g].child[1] == p] = x;
        nodes_[x].parent = g;
        nodes_[x].child[d ^ 1] = p;
        nodes_[p].parent = x;
        nodes_[p].child[d] = b;
        if (b != -1) nodes_[b].parent = p;
        pull(p);
        pull(x);
    }

    void splay(int x) {
        stack_.clear();
        for (int y = x;; y = nodes_[y].parent) {
            stack_.push_back(y);
            if (is_root(y)) break;
        }
        for (int i = int(stack_.size()) - 1; i >= 0; --i) push(stack_[i]);
        while (!is_root(x)) {
            int p = nodes_[x].parent, g = nodes_[p].parent;
            if (!is_root(p)) {
                bool aligned = (nodes_[g].child[1] == p) == (nodes_[p].child[1] == x);
                rotate(aligned ? p : x);
            }
            rotate(x);
        }
    }

    // 木の根から v へのパスを一つの補助木にし、v をその根にする。
    void access(int v) {
        assert(0 <= v && v < int(nodes_.size()));
        int last = -1;
        for (int x = v; x != -1; x = nodes_[x].parent) {
            splay(x);
            // 外れた右の子の parent は補助木の外への接続として残す。
            nodes_[x].child[1] = last;
            pull(x);
            last = x;
        }
        splay(v);
    }

    void expose(int u, int v) {
        access(u);
        flip(u);
        access(v);
    }
};
