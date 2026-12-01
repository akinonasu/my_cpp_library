#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <iostream>
#include <iterator>
#include <limits>
#include <optional>
#include <print>
#include <vector>

// Lazy Segment Tree (0-indexed, [l, r))
// 事前条件:
//   - (S, op, e) がモノイド、F が S 上の準同型写像の集合で id() が恒等写像であること
//   - composition(f, g) は f(g(x))（f が後、g が先）を表すこと
//   - max_right / min_left では g(e()) == true かつ g に単調性があること
// 計算量:
//   - 構築: 時間 O(N), 空間 O(N)
//   - set, get, prod, apply, max_right, min_left: 時間 O(log N)
//   - all_prod: 時間 O(1)
template <class S, auto op, auto e, class F, auto mapping, auto composition, auto id>
struct LazySegTree {
    LazySegTree() : LazySegTree(0) {}

    explicit LazySegTree(long n) : n_(n) {
        assert(n >= 0);
        size_ = static_cast<long>(std::bit_ceil(static_cast<unsigned long>(n_)));
        log_ = std::countr_zero(static_cast<unsigned long>(size_));
        d_.assign(2 * size_, e());
        lz_.assign(size_, id());
    }

    explicit LazySegTree(const std::vector<S>& v) : n_(std::ssize(v)) {
        size_ = static_cast<long>(std::bit_ceil(static_cast<unsigned long>(n_)));
        log_ = std::countr_zero(static_cast<unsigned long>(size_));
        d_.assign(2 * size_, e());
        lz_.assign(size_, id());
        for (long i = 0; i < n_; ++i)
            d_[size_ + i] = v[i];
        for (long i = size_ - 1; i >= 1; --i)
            update(i);
    }

    template <class U>
        requires(!std::same_as<U, S> && std::constructible_from<S, U>)
    explicit LazySegTree(const std::vector<U>& v) : n_(std::ssize(v)) {
        size_ = static_cast<long>(std::bit_ceil(static_cast<unsigned long>(n_)));
        log_ = std::countr_zero(static_cast<unsigned long>(size_));
        d_.assign(2 * size_, e());
        lz_.assign(size_, id());
        for (long i = 0; i < n_; ++i)
            d_[size_ + i] = S(v[i]);
        for (long i = size_ - 1; i >= 1; --i)
            update(i);
    }

    void set(long p, S x) {
        assert(0 <= p && p < n_);
        p += size_;
        for (long i = log_; i >= 1; --i)
            push(p >> i);
        d_[p] = x;
        for (long i = 1; i <= log_; ++i)
            update(p >> i);
    }

    S get(long p) {
        assert(0 <= p && p < n_);
        p += size_;
        for (long i = log_; i >= 1; --i)
            push(p >> i);
        return d_[p];
    }

    S prod(long l, long r) {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r) return e();
        l += size_;
        r += size_;
        for (long i = log_; i >= 1; --i) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        S sml = e(), smr = e();
        while (l < r) {
            if (l & 1) sml = op(sml, d_[l++]);
            if (r & 1) smr = op(d_[--r], smr);
            l >>= 1;
            r >>= 1;
        }
        return op(sml, smr);
    }

    S all_prod() const { return d_[1]; }

    void apply(long p, F f) {
        assert(0 <= p && p < n_);
        p += size_;
        for (long i = log_; i >= 1; --i)
            push(p >> i);
        d_[p] = mapping(f, d_[p]);
        for (long i = 1; i <= log_; ++i)
            update(p >> i);
    }

    void apply(long l, long r, F f) {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r) return;
        l += size_;
        r += size_;
        for (long i = log_; i >= 1; --i) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        {
            long l2 = l, r2 = r;
            while (l < r) {
                if (l & 1) all_apply(l++, f);
                if (r & 1) all_apply(--r, f);
                l >>= 1;
                r >>= 1;
            }
            l = l2;
            r = r2;
        }
        for (long i = 1; i <= log_; ++i) {
            if (((l >> i) << i) != l) update(l >> i);
            if (((r >> i) << i) != r) update((r - 1) >> i);
        }
    }

    template <class Pred>
    long max_right(long l, Pred g) {
        assert(0 <= l && l <= n_);
        assert(g(e()));
        if (l == n_) return n_;
        l += size_;
        for (long i = log_; i >= 1; --i)
            push(l >> i);
        S sm = e();
        do {
            while ((l & 1) == 0)
                l >>= 1;
            if (!g(op(sm, d_[l]))) {
                while (l < size_) {
                    push(l);
                    l = 2 * l;
                    if (g(op(sm, d_[l]))) {
                        sm = op(sm, d_[l]);
                        ++l;
                    }
                }
                return l - size_;
            }
            sm = op(sm, d_[l]);
            ++l;
        } while ((l & -l) != l);
        return n_;
    }

    template <class Pred>
    long min_left(long r, Pred g) {
        assert(0 <= r && r <= n_);
        assert(g(e()));
        if (r == 0) return 0;
        r += size_;
        for (long i = log_; i >= 1; --i)
            push((r - 1) >> i);
        S sm = e();
        do {
            --r;
            while (r > 1 && (r & 1))
                r >>= 1;
            if (!g(op(d_[r], sm))) {
                while (r < size_) {
                    push(r);
                    r = 2 * r + 1;
                    if (g(op(d_[r], sm))) {
                        sm = op(d_[r], sm);
                        --r;
                    }
                }
                return r + 1 - size_;
            }
            sm = op(d_[r], sm);
        } while ((r & -r) != r);
        return 0;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "LazySegTree (n=" << n_ << "): [";
        for (long i = 0; i < n_; ++i) {
            if (i > 0) std::cerr << ", ";
            long p = size_ + i;
            S val = d_[p];
            for (long k = 1; k <= log_; ++k)
                val = mapping(lz_[p >> k], val);
            std::cerr << val;
        }
        std::cerr << "]\n";
#endif
    }

   private:
    long n_;
    long size_;
    long log_;
    std::vector<S> d_;
    std::vector<F> lz_;

    void update(long k) { d_[k] = op(d_[2 * k], d_[2 * k + 1]); }

    void all_apply(long k, F f) {
        d_[k] = mapping(f, d_[k]);
        if (k < size_) lz_[k] = composition(f, lz_[k]);
    }

    void push(long k) {
        all_apply(2 * k, lz_[k]);
        all_apply(2 * k + 1, lz_[k]);
        lz_[k] = id();
    }
};

// 区間和クエリ用ノード
template <class T>
struct SumNode {
    T sum = 0;
    T size = 0;
    SumNode() = default;
    SumNode(T val) : sum(val), size(1) {}
    SumNode(T sum, T size) : sum(sum), size(size) {}
    operator T() const { return sum; }
    friend std::ostream& operator<<(std::ostream& os, const SumNode& node) { return os << node.sum; }
};

template <class T>
struct std::formatter<SumNode<T>> : std::formatter<T> {
    auto format(const SumNode<T>& node, auto& ctx) const { return std::formatter<T>::format(node.sum, ctx); }
};

// アフィン変換用作用素 f(x) = a * x + b
template <class T>
struct Affine {
    T a = 1;
    T b = 0;
};

namespace internal::lazy_ops {

template <class T>
struct AddMin {
    static constexpr T inf = std::numeric_limits<T>::max() / 4;
    static constexpr T op(T a, T b) { return std::min(a, b); }
    static constexpr T e() { return inf; }
    static constexpr T mapping(T f, T s) { return (s >= inf ? inf : s + f); }
    static constexpr T composition(T f, T g) { return f + g; }
    static constexpr T id() { return 0; }
};

template <class T>
struct AddMax {
    static constexpr T inf = std::numeric_limits<T>::max() / 4;
    static constexpr T op(T a, T b) { return std::max(a, b); }
    static constexpr T e() { return -inf; }
    static constexpr T mapping(T f, T s) { return (s <= -inf ? -inf : s + f); }
    static constexpr T composition(T f, T g) { return f + g; }
    static constexpr T id() { return 0; }
};

template <class T>
struct AddSum {
    using S = SumNode<T>;
    static constexpr S op(S a, S b) { return {a.sum + b.sum, a.size + b.size}; }
    static constexpr S e() { return {0, 0}; }
    static constexpr S mapping(T f, S s) { return {s.sum + f * s.size, s.size}; }
    static constexpr T composition(T f, T g) { return f + g; }
    static constexpr T id() { return 0; }
};

template <class T>
struct UpdateMin {
    static constexpr T inf = std::numeric_limits<T>::max() / 4;
    using F = std::optional<T>;
    static constexpr T op(T a, T b) { return std::min(a, b); }
    static constexpr T e() { return inf; }
    static constexpr T mapping(F f, T s) { return f.value_or(s); }
    static constexpr F composition(F f, F g) { return f.has_value() ? f : g; }
    static constexpr F id() { return std::nullopt; }
};

template <class T>
struct UpdateMax {
    static constexpr T inf = std::numeric_limits<T>::max() / 4;
    using F = std::optional<T>;
    static constexpr T op(T a, T b) { return std::max(a, b); }
    static constexpr T e() { return -inf; }
    static constexpr T mapping(F f, T s) { return f.value_or(s); }
    static constexpr F composition(F f, F g) { return f.has_value() ? f : g; }
    static constexpr F id() { return std::nullopt; }
};

template <class T>
struct UpdateSum {
    using S = SumNode<T>;
    using F = std::optional<T>;
    static constexpr S op(S a, S b) { return {a.sum + b.sum, a.size + b.size}; }
    static constexpr S e() { return {0, 0}; }
    static constexpr S mapping(F f, S s) { return f.has_value() ? S{*f * s.size, s.size} : s; }
    static constexpr F composition(F f, F g) { return f.has_value() ? f : g; }
    static constexpr F id() { return std::nullopt; }
};

template <class T>
struct AffineSum {
    using S = SumNode<T>;
    using F = Affine<T>;
    static constexpr S op(S a, S b) { return {a.sum + b.sum, a.size + b.size}; }
    static constexpr S e() { return {0, 0}; }
    static constexpr S mapping(F f, S s) { return {s.sum * f.a + f.b * s.size, s.size}; }
    static constexpr F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
    static constexpr F id() { return {1, 0}; }
};

}  // namespace internal::lazy_ops

// 頻出 Lazy Segment Tree エイリアス (デフォルト型: long)

// 区間加算・区間最小値
template <class T = long>
using RangeAddMin =
    LazySegTree<T, internal::lazy_ops::AddMin<T>::op, internal::lazy_ops::AddMin<T>::e, T, internal::lazy_ops::AddMin<T>::mapping,
                internal::lazy_ops::AddMin<T>::composition, internal::lazy_ops::AddMin<T>::id>;

// 区間加算・区間最大値
template <class T = long>
using RangeAddMax =
    LazySegTree<T, internal::lazy_ops::AddMax<T>::op, internal::lazy_ops::AddMax<T>::e, T, internal::lazy_ops::AddMax<T>::mapping,
                internal::lazy_ops::AddMax<T>::composition, internal::lazy_ops::AddMax<T>::id>;

// 区間加算・区間和
template <class T = long>
using RangeAddSum =
    LazySegTree<SumNode<T>, internal::lazy_ops::AddSum<T>::op, internal::lazy_ops::AddSum<T>::e, T, internal::lazy_ops::AddSum<T>::mapping,
                internal::lazy_ops::AddSum<T>::composition, internal::lazy_ops::AddSum<T>::id>;

// 区間変更・区間最小値
template <class T = long>
using RangeUpdateMin = LazySegTree<T, internal::lazy_ops::UpdateMin<T>::op, internal::lazy_ops::UpdateMin<T>::e, std::optional<T>,
                                   internal::lazy_ops::UpdateMin<T>::mapping, internal::lazy_ops::UpdateMin<T>::composition,
                                   internal::lazy_ops::UpdateMin<T>::id>;

// 区間変更・区間最大値
template <class T = long>
using RangeUpdateMax = LazySegTree<T, internal::lazy_ops::UpdateMax<T>::op, internal::lazy_ops::UpdateMax<T>::e, std::optional<T>,
                                   internal::lazy_ops::UpdateMax<T>::mapping, internal::lazy_ops::UpdateMax<T>::composition,
                                   internal::lazy_ops::UpdateMax<T>::id>;

// 区間変更・区間和
template <class T = long>
using RangeUpdateSum = LazySegTree<SumNode<T>, internal::lazy_ops::UpdateSum<T>::op, internal::lazy_ops::UpdateSum<T>::e, std::optional<T>,
                                   internal::lazy_ops::UpdateSum<T>::mapping, internal::lazy_ops::UpdateSum<T>::composition,
                                   internal::lazy_ops::UpdateSum<T>::id>;

// 区間アフィン変換 (a * x + b)・区間和
template <class T = long>
using RangeAffineSum = LazySegTree<SumNode<T>, internal::lazy_ops::AffineSum<T>::op, internal::lazy_ops::AffineSum<T>::e, Affine<T>,
                                   internal::lazy_ops::AffineSum<T>::mapping, internal::lazy_ops::AffineSum<T>::composition,
                                   internal::lazy_ops::AffineSum<T>::id>;
