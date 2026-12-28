#pragma once
#include <cassert>
#ifdef LOCAL
#include <iostream>
#endif
#include <utility>
#include <vector>

// 頂点に値を持つ動的な森。連結な u から v へのパス（両端を含む）を一括更新し、順序付きの積を取る。
// (S, op, e) は可換とは限らないモノイド。mapping(f, x) は各頂点に同じ写像を施した積で、
// op を保つこと。composition(f, g) は g の後に f、id() は恒等写像。位置に依存する更新は不可。
// 頂点数だけ指定した場合は各頂点を leaf() で初期化する。和に加算する場合は S に長さを持たせ、
// e() の長さを 0、leaf() および各頂点の長さを 1 とする。
// 各演算が定数時間なら、孤立点からの構築・空間 O(n)、辺操作・連結判定・点操作・パス操作は償却 O(log n)。
// 初期辺がある場合は無向森の隣接リストと頂点値を渡す。各辺を両端に 1 回ずつ記録する。構築 O(n log(n+2))。
template <class S, auto op, auto e, class F, auto mapping, auto composition, auto id, auto leaf = e>
struct LazyLinkCutTree {
    explicit LazyLinkCutTree(int n) {
        assert(n >= 0);
        nodes_.assign(n, Node(leaf()));
    }

    explicit LazyLinkCutTree(const std::vector<S>& a) {
        nodes_.reserve(a.size());
        for (const auto& x : a) nodes_.emplace_back(x);
    }

    LazyLinkCutTree(const std::vector<std::vector<int>>& g, const std::vector<S>& a) : LazyLinkCutTree(a) {
        assert(g.size() == a.size());
        for (int u = 0; u < int(g.size()); ++u)
            for (int v : g[u])
                if (u < v) link(u, v);
    }

    S get(int v) {
        access(v);
        return nodes_[v].value;
    }

    void set(int v, const S& x) {
        access(v);
        nodes_[v].value = x;
        pull(v);
    }

    bool same(int u, int v) {
        expose(u, v);
        // 連結なら u は v の補助木に入る。別の木なら u は親を持たないまま。
        return u == v || nodes_[u].parent != -1;
    }

    // 既に連結なら辺を追加せず false。
    bool link(int u, int v) {
        if (same(u, v)) return false;
        nodes_[u].parent = v;
        return true;
    }

    // 辺 {u, v} がなければ削除せず false。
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
        return nodes_[v].prod[0];
    }

    void apply(int u, int v, const F& f) {
        expose(u, v);
        assert(u == v || nodes_[u].parent != -1);
        act(v, f);
    }

    void dump() const {
#ifdef LOCAL
        if constexpr (requires(const S& x) { std::cerr << x; }) {
            auto copy = *this;
            std::cerr << '[';
            for (int i = 0; i < int(nodes_.size()); ++i) {
                if (i) std::cerr << ' ';
                std::cerr << copy.get(i);
            }
            std::cerr << "]\n";
        } else {
            std::cerr << "size = " << nodes_.size() << '\n';
        }
#endif
    }

   private:
    struct Node {
        int parent = -1, child[2] = {-1, -1};
        bool reversed = false, pending = false;
        S value, prod[2];
        F lazy = id();
        explicit Node(const S& x) : value(x), prod{x, x} {}
    };
    std::vector<Node> nodes_;
    std::vector<int> stack_;

    // 補助木内での左右。根では parent が別の補助木を指す場合も含めて -1。
    int side(int x) const {
        int p = nodes_[x].parent;
        if (p == -1) return -1;
        if (nodes_[p].child[0] == x) return 0;
        return nodes_[p].child[1] == x ? 1 : -1;
    }

    void pull(int x) {
        auto& t = nodes_[x];
        for (int d = 0; d < 2; ++d) {
            int a = t.child[d], b = t.child[d ^ 1];
            t.prod[d] = a == -1 ? t.value : op(nodes_[a].prod[d], t.value);
            if (b != -1) t.prod[d] = op(t.prod[d], nodes_[b].prod[d]);
        }
    }

    void reverse(int x) {
        auto& t = nodes_[x];
        std::swap(t.child[0], t.child[1]);
        std::swap(t.prod[0], t.prod[1]);
        t.reversed = !t.reversed;
    }

    void act(int x, const F& f) {
        auto& t = nodes_[x];
        t.value = mapping(f, t.value);
        for (auto& s : t.prod) s = mapping(f, s);
        t.lazy = composition(f, t.lazy);
        t.pending = true;
    }

    // 同じ写像を全頂点に施すため、反転と作用はどちらを先に伝えてもよい。
    void push(int x) {
        auto& t = nodes_[x];
        if (!t.reversed && !t.pending) return;
        for (int c : t.child) {
            if (c == -1) continue;
            if (t.reversed) reverse(c);
            if (t.pending) act(c, t.lazy);
        }
        if (t.pending) t.lazy = id();
        t.reversed = t.pending = false;
    }

    void rotate(int x) {
        int p = nodes_[x].parent, g = nodes_[p].parent;
        int d = side(x), up = side(p);
        if (up != -1) nodes_[g].child[up] = x;
        nodes_[x].parent = g;
        int middle = nodes_[x].child[d ^ 1];
        nodes_[p].child[d] = middle;
        if (middle != -1) nodes_[middle].parent = p;
        nodes_[x].child[d ^ 1] = p;
        nodes_[p].parent = x;
        pull(p);
        pull(x);
    }

    void splay(int x) {
        // 回転で作用範囲が変わる前に、補助木の根から x までの遅延を解消する。
        stack_.clear();
        for (int y = x;; y = nodes_[y].parent) {
            stack_.push_back(y);
            if (side(y) == -1) break;
        }
        for (auto it = stack_.rbegin(); it != stack_.rend(); ++it) push(*it);
        while (side(x) != -1) {
            int p = nodes_[x].parent;
            if (side(p) != -1) rotate(side(p) == side(x) ? p : x);
            rotate(x);
        }
    }

    void access(int v) {
        assert(0 <= v && v < int(nodes_.size()));
        int path = -1;
        for (int x = v; x != -1; x = nodes_[x].parent) {
            splay(x);
            // 外す右部分木もつなぐ部分木も、parent は x のまま。
            nodes_[x].child[1] = path;
            pull(x);
            path = x;
        }
        splay(v);
    }

    void expose(int u, int v) {
        access(u);
        reverse(u);
        access(v);
    }
};
