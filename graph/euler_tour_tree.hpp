#pragma once
#include <cassert>
#include <cstdint>
#ifdef LOCAL
#include <iostream>
#endif
#include <map>
#include <utility>
#include <vector>

// 頂点に値を持つ動的な森。頂点は [0,n)。部分木は既存の辺 {v,p} を除いた v 側で、v 自身を含む。
// 初期値・加算値は負でもよい。3n と操作回数は int の範囲とし、頂点値・総和は __int128_t で保持。
// 孤立点からの構築・空間 O(n)。辺の追加・削除、連結判定、点取得、部分木加算・部分木和は償却 O(log(n+2))。
// 初期辺がある場合は無向森の隣接リストと頂点値を渡す。各辺を両端に 1 回ずつ記録する。構築 O(n log(n+2))。
struct EulerTourTree {
    explicit EulerTourTree(const std::vector<long>& a) : n_(int(a.size())), nodes_(3 * n_ + 1) {
        for (int v = 0; v < n_; ++v) {
            nodes_[v + 1].value = nodes_[v + 1].sum = a[v];
            nodes_[v + 1].count = 1;
        }
        for (int i = 1; i < n_; ++i) free_.push_back(n_ + 2 * i - 1);
    }

    EulerTourTree(const std::vector<std::vector<int>>& g, const std::vector<long>& a) : EulerTourTree(a) {
        assert(g.size() == a.size());
        for (int u = 0; u < int(g.size()); ++u)
            for (int v : g[u])
                if (u < v) link(u, v);
    }

    __int128_t get(int v) {
        assert(0 <= v && v < n_);
        splay(v + 1);
        return nodes_[v + 1].value;
    }

    bool same(int u, int v) {
        assert(0 <= u && u < n_ && 0 <= v && v < n_);
        splay(u + 1);
        splay(v + 1);
        return u == v || nodes_[u + 1].parent != 0;
    }

    // 既に連結なら変更せず false。
    bool link(int u, int v) {
        if (u > v) std::swap(u, v);
        if (same(u, v)) return false;
        int x = free_.back();
        free_.pop_back();
        edges_[{u, v}] = x;

        // same で u,v はそれぞれのスプレー木の根。u の直後に u→v、v からの巡回列、v→u を挿入する。
        auto [l, r] = detach(v + 1);
        attach(v + 1, 0, join(r, l));
        auto [before, after] = detach(u + 1);
        attach(u + 1, before, 0);
        attach(x + 1, v + 1, after);
        attach(x, u + 1, x + 1);
        return true;
    }

    // 辺 {u,v} がなければ変更せず false。
    bool cut(int u, int v) {
        assert(0 <= u && u < n_ && 0 <= v && v < n_);
        if (u > v) std::swap(u, v);
        auto it = edges_.find({u, v});
        if (it == edges_.end()) return false;
        auto [x, y] = expose(it->second);
        auto [l, rest] = detach(x);
        auto [middle, r] = detach(y);
        join(r, l);
        free_.push_back(it->second);
        edges_.erase(it);
        return true;
    }

    void subtree_add(int v, int p, long delta) {
        subtree(v, p, delta);
    }

    __int128_t subtree_sum(int v, int p) {
        return subtree(v, p, 0);
    }

    void dump() const {
#ifdef LOCAL
        auto copy = *this;
        std::cerr << '[';
        for (int v = 0; v < n_; ++v) {
            if (v) std::cerr << ' ';
            auto x = copy.get(v);
            if (x < 0) {
                std::cerr << '-';
                x = -x;
            }
            char buf[40];
            int len = 0;
            do {
                buf[len++] = char('0' + x % 10);
                x /= 10;
            } while (x);
            while (len) std::cerr << buf[--len];
        }
        std::cerr << "]\n";
#endif
    }

   private:
    // 0 は空、1..n は各頂点 1 個の印、残りは辺を往復する 2 個ずつの印。集計するのは頂点だけ。
    struct Node {
        int parent = 0, child[2] = {}, count = 0;
        __int128_t value = 0, sum = 0, lazy = 0;
    };
    int n_;
    std::vector<Node> nodes_;
    std::vector<int> free_;
    std::map<std::pair<int, int>, int> edges_;

    void pull(int x) {
        auto& t = nodes_[x];
        auto& l = nodes_[t.child[0]];
        auto& r = nodes_[t.child[1]];
        t.count = l.count + (x <= n_) + r.count;
        t.sum = l.sum + t.value + r.sum;
    }

    void apply(int x, __int128_t delta) {
        if (!x) return;
        auto& t = nodes_[x];
        if (x <= n_) t.value += delta;
        t.sum += delta * t.count;
        t.lazy += delta;
    }

    void push(int x) {
        auto& t = nodes_[x];
        if (!t.lazy) return;
        apply(t.child[0], t.lazy);
        apply(t.child[1], t.lazy);
        t.lazy = 0;
    }

    void rotate(int x) {
        int p = nodes_[x].parent, g = nodes_[p].parent;
        int d = nodes_[p].child[1] == x, b = nodes_[x].child[d ^ 1];
        if (g) nodes_[g].child[nodes_[g].child[1] == p] = x;
        nodes_[x].parent = g;
        nodes_[x].child[d ^ 1] = p;
        nodes_[p].parent = x;
        nodes_[p].child[d] = b;
        if (b) nodes_[b].parent = p;
        pull(p);
        pull(x);
    }

    // 加算は列の順序を変えない。回転に関わる頂点だけ、上から順に遅延を伝播すればよい。
    void splay(int x, int stop = 0) {
        while (nodes_[x].parent != stop) {
            int p = nodes_[x].parent, g = nodes_[p].parent;
            if (g != stop) push(g);
            push(p);
            push(x);
            if (g != stop) {
                bool aligned = (nodes_[g].child[1] == p) == (nodes_[p].child[1] == x);
                rotate(aligned ? p : x);
            }
            rotate(x);
        }
        push(x);
    }

    void attach(int x, int l, int r) {
        nodes_[x].child[0] = l;
        nodes_[x].child[1] = r;
        if (l) nodes_[l].parent = x;
        if (r) nodes_[r].parent = x;
        pull(x);
    }

    std::pair<int, int> detach(int x) {
        int l = nodes_[x].child[0], r = nodes_[x].child[1];
        if (l) nodes_[l].parent = 0;
        if (r) nodes_[r].parent = 0;
        attach(x, 0, 0);
        return {l, r};
    }

    int join(int l, int r) {
        if (!l || !r) return l ? l : r;
        while (nodes_[l].child[1]) l = nodes_[l].child[1];
        splay(l);
        attach(l, nodes_[l].child[0], r);
        return l;
    }

    // 辺の往復の印を根 x と右の子 y に置く。列は L,x,M,y,R で、M と R,L が辺を切った後の巡回列。
    std::pair<int, int> expose(int first) {
        int x = first, y = first + 1;
        splay(x);
        splay(y, x);
        if (nodes_[x].child[0] == y) {
            rotate(y);
            std::swap(x, y);
        }
        return {x, y};
    }

    __int128_t subtree(int v, int p, long delta) {
        auto it = edges_.find(v < p ? std::pair{v, p} : std::pair{p, v});
        assert(it != edges_.end());
        auto [x, y] = expose(it->second);
        // p→v から v→p の間だけが v の部分木。巡回列の端をまたぐときは両端を扱う。
        auto update = [&](int i) {
            apply(i, delta);
            return nodes_[i].sum;
        };
        __int128_t ans;
        if (x == it->second + (v < p)) {
            ans = update(nodes_[y].child[0]);
        } else {
            ans = update(nodes_[x].child[0]) + update(nodes_[y].child[1]);
        }
        pull(y);
        pull(x);
        return ans;
    }
};
