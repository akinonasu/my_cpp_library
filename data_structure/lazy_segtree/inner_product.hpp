#pragma once

#include <cassert>
#include <iostream>
#include <vector>

#include "../lazy_segtree.hpp"

// ノード: sum(A*B), sum(A), sum(B), len
// 同じ長さの 2 列への区間加算と区間内積。区間は [l, r)、空区間の和は 0。
// 途中の積と和は T に収まること。構築・空間 O(n)、更新・取得は O(log(n+2))。
template <class T = long>
struct InnerProductNode {
    T sum_ab = 0;
    T sum_a = 0;
    T sum_b = 0;
    T len = 0;

    InnerProductNode() = default;
    InnerProductNode(T a, T b) : sum_ab(a * b), sum_a(a), sum_b(b), len(1) {}
    InnerProductNode(T ab, T a, T b, T l) : sum_ab(ab), sum_a(a), sum_b(b), len(l) {}
    friend std::ostream& operator<<(std::ostream& os, const InnerProductNode& x) { return os << '(' << x.sum_a << ',' << x.sum_b << ')'; }
};

// 作用素: (Aへの加算値, Bへの加算値)
template <class T = long>
struct AddPair {
    T add_a = 0;
    T add_b = 0;
};

namespace inner_product_ops {
template <class T>
constexpr InnerProductNode<T> op(const InnerProductNode<T>& l, const InnerProductNode<T>& r) {
    return {l.sum_ab + r.sum_ab, l.sum_a + r.sum_a, l.sum_b + r.sum_b, l.len + r.len};
}

template <class T>
constexpr InnerProductNode<T> e() {
    return {0, 0, 0, 0};
}

template <class T>
constexpr InnerProductNode<T> mapping(const AddPair<T>& f, const InnerProductNode<T>& s) {
    return {s.sum_ab + f.add_a * s.sum_b + f.add_b * s.sum_a + f.add_a * f.add_b * s.len, s.sum_a + f.add_a * s.len,
            s.sum_b + f.add_b * s.len, s.len};
}

template <class T>
constexpr AddPair<T> composition(const AddPair<T>& f, const AddPair<T>& g) {
    return {f.add_a + g.add_a, f.add_b + g.add_b};
}

template <class T>
constexpr AddPair<T> id() {
    return {0, 0};
}
}  // namespace inner_product_ops

// --- ラッパークラス ---
template <class T = long>
class RangeInnerProduct {
   private:
    using Node = InnerProductNode<T>;
    using F = AddPair<T>;
    using Tree = LazySegTree<Node, inner_product_ops::op<T>, inner_product_ops::e<T>, F, inner_product_ops::mapping<T>,
                             inner_product_ops::composition<T>, inner_product_ops::id<T>>;
    Tree seg_;
    int n_;

   public:
    RangeInnerProduct(const std::vector<T>& a, const std::vector<T>& b) : n_(static_cast<int>(a.size())) {
        assert(a.size() == b.size());
        std::vector<Node> init(n_);
        for (int i = 0; i < n_; i++)
            init[i] = Node(a[i], b[i]);
        seg_ = Tree(init);
    }

    // A[l, r) に val を加算
    void apply_add_a(int l, int r, T val) { seg_.apply(l, r, F{.add_a = val, .add_b = 0}); }

    // B[l, r) に val を加算
    void apply_add_b(int l, int r, T val) { seg_.apply(l, r, F{.add_a = 0, .add_b = val}); }

    // 両方に同時に加算
    void apply_add_both(int l, int r, T val_a, T val_b) { seg_.apply(l, r, F{.add_a = val_a, .add_b = val_b}); }

    // sum(A[i] * B[i]) を取得
    T prod_inner_product(int l, int r) { return seg_.prod(l, r).sum_ab; }

    // sum(A[i]) を取得
    T prod_sum_a(int l, int r) { return seg_.prod(l, r).sum_a; }

    // sum(B[i]) を取得
    T prod_sum_b(int l, int r) { return seg_.prod(l, r).sum_b; }

    int size() const { return n_; }

    void dump() const {
#ifdef LOCAL
        seg_.dump();
#endif
    }
};
