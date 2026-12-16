#pragma once

#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

#include "../monoid.hpp"

// 永続セグメント木。初期版は 0。set(v, p, x) は版 v を残したまま新しい版番号を返す。
// (S, op, e) はモノイド。prod(v, l, r) は [l, r) の左からの積。空区間の積は e()。
// 長さ n、版数、節点数は int に収まること。演算と S のコピーは O(1) とする。
// 長さ指定は全要素 e() で構築時間・空間 O(1)、配列指定は O(n+1)。
// set は償却時間・追加空間 O(log(n+2))、get・prod は O(log(n+2))、all_prod は O(1)。
template <class S, auto op, auto e>
struct PersistentSegTree {
    explicit PersistentSegTree(int n = 0) : n_(n) { assert(n >= 0); }

    explicit PersistentSegTree(const std::vector<S>& a) : PersistentSegTree(int(a.size())) {
        if (n_ > 0) {
            nodes_.reserve(2L * n_);
            roots_[0] = build(a, 0, n_);
        }
    }

    int size() const { return n_; }
    int versions() const { return int(roots_.size()); }

    int set(int v, int p, S x) {
        assert(0 <= v && v < versions() && 0 <= p && p < n_);
        int next = update(roots_[v], 0, n_, p, x);
        roots_.push_back(next);
        return versions() - 1;
    }

    S get(int v, int p) const {
        assert(0 <= p && p < n_);
        return prod(v, p, p + 1);
    }

    S prod(int v, int l, int r) const {
        assert(0 <= v && v < versions() && 0 <= l && l <= r && r <= n_);
        if (l == r) return e();
        return query(roots_[v], 0, n_, l, r);
    }

    S all_prod(int v) const {
        assert(0 <= v && v < versions());
        return nodes_[roots_[v]].value;
    }

    // 最後に作った版の各要素を出力する。
    void dump() const {
#ifdef LOCAL
        int v = versions() - 1;
        std::cerr << "PersistentSegTree (v=" << v << "): [";
        for (int i = 0; i < n_; ++i) {
            if (i) std::cerr << ", ";
            std::cerr << get(v, i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    struct Node {
        S value;
        int left, right;
    };
    int n_;
    std::vector<Node> nodes_{{e(), 0, 0}};  // 節点 0 は全要素が単位元の任意の区間を表す。
    std::vector<int> roots_{0};

    int append(Node node) {
        assert(nodes_.size() < std::numeric_limits<int>::max());
        nodes_.push_back(node);
        return int(nodes_.size()) - 1;
    }

    int join(int left, int right) {
        return append({op(nodes_[left].value, nodes_[right].value), left, right});
    }

    int build(const std::vector<S>& a, int l, int r) {
        if (r - l == 1) return append({a[l], 0, 0});
        int m = l + (r - l) / 2;
        int left = build(a, l, m);
        int right = build(a, m, r);
        return join(left, right);
    }

    // 更新経路だけを作り直す。再帰中に nodes_ が再確保され得るので添字を先にコピーする。
    int update(int k, int l, int r, int p, const S& x) {
        if (r - l == 1) return append({x, 0, 0});
        int m = l + (r - l) / 2;
        int left = nodes_[k].left, right = nodes_[k].right;
        if (p < m) left = update(left, l, m, p, x);
        else right = update(right, m, r, p, x);
        return join(left, right);
    }

    S query(int k, int l, int r, int a, int b) const {
        if (k == 0 || b <= l || r <= a) return e();
        if (a <= l && r <= b) return nodes_[k].value;
        int m = l + (r - l) / 2;
        return op(query(nodes_[k].left, l, m, a, b), query(nodes_[k].right, m, r, a, b));
    }
};

// 例: MonoidPersistentSegTree<monoid::Max<>>。自作の M も S, op, e を定義すれば使える。
template <class M>
using MonoidPersistentSegTree = PersistentSegTree<typename M::S, M::op, M::e>;

// 永続セグメント木で点代入・区間和。途中の和も T に収まること。
template <class T = long>
using PersistentRangeSum = PersistentSegTree<T, monoid::Sum<T>::op, monoid::Sum<T>::e>;
