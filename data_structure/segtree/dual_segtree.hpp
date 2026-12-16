#pragma once

#include <bit>
#include <cassert>
#include <iostream>
#include <vector>

#include "../monoid.hpp"

// 双対セグメント木。区間 [l, r) への作用と一点取得。値 S 同士の演算は不要。
// F は S 上の写像で id() は恒等写像。mapping(f, x) = f(x)、composition(f, g) = f ∘ g（g が先）。
// 0 <= n < 2^30。作用・合成は O(1) とする。空区間への作用は何もしない。
// 構築時間・空間 O(n+1)、apply・set・get は時間 O(log(n+2))。
template <class S, class F, auto mapping, auto composition, auto id>
struct DualSegTree {
    explicit DualSegTree(int n = 0, const S& value = S{}) : n_(n) {
        init();
        data_.assign(n_, value);
    }

    explicit DualSegTree(const std::vector<S>& a) : n_(int(a.size())), data_(a) { init(); }

    int size() const { return n_; }

    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r) return;
        l += size_;
        r += size_;
        // 一部だけ更新する節点の作用を先に下ろす。親の作用は常に子の作用より新しくなる。
        for (int i = log_; i > 0; --i) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        while (l < r) {
            if (l & 1) apply_node(l++, f);
            if (r & 1) apply_node(--r, f);
            l >>= 1;
            r >>= 1;
        }
    }

    void apply(int p, F f) {
        assert(0 <= p && p < n_);
        apply(p, p + 1, f);
    }

    // これまでの作用を反映した後、値を x で上書きする。
    void set(int p, S x) {
        assert(0 <= p && p < n_);
        for (int i = log_; i > 0; --i) push((p + size_) >> i);
        data_[p] = x;
    }

    S get(int p) const {
        assert(0 <= p && p < n_);
        S x = data_[p];
        for (int k = (p + size_) / 2; k; k /= 2) x = mapping(lazy_[k], x);
        return x;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "DualSegTree (n=" << n_ << "): [";
        for (int i = 0; i < n_; ++i) {
            if (i) std::cerr << ", ";
            std::cerr << get(i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    int n_, size_, log_;
    std::vector<S> data_;
    std::vector<F> lazy_;

    void init() {
        assert(0 <= n_ && n_ < (1 << 30));
        size_ = int(std::bit_ceil(unsigned(n_)));
        log_ = std::countr_zero(unsigned(size_));
        lazy_.assign(size_, id());
    }

    void apply_node(int k, const F& f) {
        if (k < size_) lazy_[k] = composition(f, lazy_[k]);
        else if (k - size_ < n_) data_[k - size_] = mapping(f, data_[k - size_]);
    }

    void push(int k) {
        apply_node(2 * k, lazy_[k]);
        apply_node(2 * k + 1, lazy_[k]);
        lazy_[k] = id();
    }
};

// 双対セグメント木で区間加算・一点取得。加算量の合成も含め、途中の和も T に収まること。
template <class T = long>
using DualRangeAdd = DualSegTree<T, T, monoid::Sum<T>::op, monoid::Sum<T>::op, monoid::Sum<T>::e>;
