#pragma once

#include <bit>
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

#include "lazy_segtree.hpp"

// 永続遅延セグメント木。LazySegTree の型（例: RangeAffineSum<>）をそのまま指定する。
// 初期版は 0。apply(v, l, r, f) は版 v の [l, r) に作用、copy_range(v, s, l, r) は
// 版 v の [l, r) だけを版 s の同じ区間で置き換え、いずれも元の版を残して新しい版番号を返す。
// 演算の条件は LazySegTree と同じ。長さ・版数・節点数は int に収まり、演算とコピーは O(1) とする。
// 構築は時間・空間 O(n+1)、更新は償却時間・追加空間 O(log(n+2))。
// get・prod は O(log(n+2))、all_prod は O(1)。空区間の積は e()。参照では節点を増やさない。
template <class Tree>
struct PersistentLazySegTree;

template <class S, auto op, auto e, class F, auto mapping, auto composition, auto id, auto leaf>
struct PersistentLazySegTree<LazySegTree<S, op, e, F, mapping, composition, id, leaf>> {
    explicit PersistentLazySegTree(int n = 0) : n_(n) {
        assert(n >= 0);
        if (n_) roots_[0] = build(0, n_, [](int) { return leaf(); });
    }

    template <class U>
    explicit PersistentLazySegTree(const std::vector<U>& a) : n_(int(a.size())) {
        if (n_) roots_[0] = build(0, n_, [&](int i) { return S(a[i]); });
    }

    int size() const { return n_; }
    int versions() const { return int(roots_.size()); }

    // 今後 q 回更新する場合の上限を確保する。各深さで複製するのは境界をまたぐ高々 2 節点。
    // 必要なら構築直後に 1 回呼ぶ。再確保時は現在の節点数・版数に比例する時間がかかる。
    void reserve_updates(int q) {
        assert(q >= 0);
        int h = n_ ? std::bit_width(unsigned(n_ - 1)) : 0;
        nodes_.reserve(nodes_.size() + 2L * h * q);
        roots_.reserve(roots_.size() + q);
    }

    int apply(int v, int l, int r, F f) {
        assert(0 <= v && v < versions() && 0 <= l && l <= r && r <= n_);
        Link base = roots_[v];
        return save(l == r ? base : splice(base, base, 0, n_, l, r, f));
    }

    int copy_range(int v, int s, int l, int r) {
        assert(0 <= v && v < versions() && 0 <= s && s < versions() && 0 <= l && l <= r && r <= n_);
        return save(l == r || v == s ? roots_[v] : splice(roots_[v], roots_[s], 0, n_, l, r, id()));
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
        return n_ ? value(roots_[v]) : e();
    }

    void dump() const {
#ifdef LOCAL
        int v = versions() - 1;
        std::cerr << "PersistentLazySegTree (v=" << v << "): [";
        for (int i = 0; i < n_; ++i) {
            if (i) std::cerr << ", ";
            std::cerr << get(v, i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    // 遅延作用は節点でなく参照側に持つ。同じ節点に別の作用を載せても元の版は変わらない。
    struct Link {
        int index = -1;
        F tag = id();
    };
    struct Node {
        S value;
        Link left, right;
    };
    int n_;
    std::vector<Node> nodes_;
    std::vector<Link> roots_{Link{}};

    int save(Link root) {
        assert(roots_.size() < std::numeric_limits<int>::max());
        roots_.push_back(root);
        return versions() - 1;
    }

    Link append(Node node) {
        assert(nodes_.size() < std::numeric_limits<int>::max());
        nodes_.push_back(node);
        return {int(nodes_.size()) - 1, id()};
    }

    Link act(F f, Link p) const { return {p.index, composition(f, p.tag)}; }
    S value(Link p) const { return mapping(p.tag, nodes_[p.index].value); }

    std::pair<Link, Link> children(Link p) const {
        const auto& node = nodes_[p.index];
        return {act(p.tag, node.left), act(p.tag, node.right)};
    }

    Link join(Link left, Link right) {
        return append({op(value(left), value(right)), left, right});
    }

    template <class Init>
    Link build(int l, int r, const Init& init) {
        if (r - l == 1) return append({init(l), {}, {}});
        int m = l + (r - l) / 2;
        Link left = build(l, m, init);
        Link right = build(m, r, init);
        return join(left, right);
    }

    // [l, r) と [a, b) は交わる。完全に含まれる部分木は共有し、境界をまたぐ節点だけ作り直す。
    // 作用 f は区間内のみに合成する。先に根で合成すると範囲外の値であふれ得る。
    Link splice(Link dst, Link src, int l, int r, int a, int b, const F& f) {
        if (a <= l && r <= b) return act(f, src);
        int m = l + (r - l) / 2;
        auto [left, right] = children(dst);
        auto [x, y] = children(src);
        if (a < m) left = splice(left, x, l, m, a, b, f);
        if (m < b) right = splice(right, y, m, r, a, b, f);
        return join(left, right);
    }

    S query(Link p, int l, int r, int a, int b) const {
        if (a <= l && r <= b) return value(p);
        int m = l + (r - l) / 2;
        const auto& node = nodes_[p.index];
        if (b <= m) return mapping(p.tag, query(node.left, l, m, a, b));
        if (m <= a) return mapping(p.tag, query(node.right, m, r, a, b));
        return mapping(p.tag, op(query(node.left, l, m, a, b), query(node.right, m, r, a, b)));
    }
};
