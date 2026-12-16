#pragma once

#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

#include "../monoid.hpp"

// 座標圧縮不要の動的セグメント木。[lo, hi) の各 long 座標の初期値は e()。
// 既定は long 全域。最大値の 1 つ先も区間端に取れるように端点だけ 128 bit で扱う。
// (S, op, e) はモノイド。prod(l, r) は座標の昇順の積で、空区間は e()。
// W = hi - lo、set した異なる座標数を k とし、k+1 は int に収まること。
// S の演算・コピーが O(1) なら、構築・all_prod は O(1)、set は償却 O(log(W+2))、
// get・prod は O(log(W+2))。1 座標 1 節点なので空間 O(k+1)。
template <class S, auto op, auto e>
struct SparseSegTree {
    explicit SparseSegTree(long lo = std::numeric_limits<long>::min(),
                           __int128_t hi = __int128_t(std::numeric_limits<long>::max()) + 1)
        : lo_(lo), hi_(hi) {
        assert(lo <= hi && hi <= __int128_t(std::numeric_limits<long>::max()) + 1);
    }

    void set(long p, S x) {
        assert(lo_ <= p && p < hi_);
        root_ = update(root_, lo_, hi_, p, x);
    }

    S get(long p) const {
        assert(lo_ <= p && p < hi_);
        int v = root_;
        while (v && nodes_[v].key != p)
            v = p < nodes_[v].key ? nodes_[v].left : nodes_[v].right;
        return nodes_[v].value;
    }

    S prod(__int128_t l, __int128_t r) const {
        assert(lo_ <= l && l <= r && r <= hi_);
        if (l == r) return e();
        return query(root_, lo_, hi_, l, r);
    }

    S all_prod() const { return nodes_[root_].prod; }

    // set した座標とその現在値だけを昇順に出力する。
    void dump() const {
#ifdef LOCAL
        auto visit = [&](auto&& self, int v) -> void {
            if (!v) return;
            const Node& t = nodes_[v];
            self(self, t.left);
            std::cerr << ' ' << t.key << ':' << t.value;
            self(self, t.right);
        };
        std::cerr << "SparseSegTree: [";
        visit(visit, root_);
        std::cerr << " ]\n";
#endif
    }

   private:
    struct Node {
        long key;
        S value, prod;
        int left, right;
    };
    long lo_;
    __int128_t hi_;
    int root_ = 0;
    std::vector<Node> nodes_{{0, e(), e(), 0, 0}};

    // 各節点にも 1 点を置く。左の部分木は [l,m)、右は [m,r) に属し、
    // 中間順でも座標順になるよう、左へは小さい方、右へは大きい方を渡す。
    int update(int v, __int128_t l, __int128_t r, long p, S& x) {
        if (!v) {
            assert(nodes_.size() < std::numeric_limits<int>::max());
            nodes_.push_back({p, x, x, 0, 0});
            return int(nodes_.size()) - 1;
        }
        if (p == nodes_[v].key) {
            nodes_[v].value = x;
        } else {
            __int128_t m = l + (r - l) / 2;
            bool left = p < m;
            if (left != (p < nodes_[v].key)) {
                std::swap(p, nodes_[v].key);
                std::swap(x, nodes_[v].value);
            }
            if (left) nodes_[v].left = update(nodes_[v].left, l, m, p, x);
            else nodes_[v].right = update(nodes_[v].right, m, r, p, x);
        }
        Node& t = nodes_[v];
        t.prod = op(op(nodes_[t.left].prod, t.value), nodes_[t.right].prod);
        return v;
    }

    S query(int v, __int128_t l, __int128_t r, __int128_t a, __int128_t b) const {
        if (!v || b <= l || r <= a) return e();
        const Node& t = nodes_[v];
        if (a <= l && r <= b) return t.prod;
        __int128_t m = l + (r - l) / 2;
        if (t.key < a) return query(t.right, m, r, a, b);
        if (t.key >= b) return query(t.left, l, m, a, b);
        return op(op(query(t.left, l, m, a, b), t.value), query(t.right, m, r, a, b));
    }
};

// 例: MonoidSparseSegTree<monoid::Max<>>。自作の M も S, op, e を定義すれば使える。
template <class M>
using MonoidSparseSegTree = SparseSegTree<typename M::S, M::op, M::e>;

// 動的セグメント木で点代入・区間和。途中の和も T に収まること。
template <class T = long>
using SparseRangeSum = SparseSegTree<T, monoid::Sum<T>::op, monoid::Sum<T>::e>;
