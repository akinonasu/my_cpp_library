#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <iostream>
#include <iterator>
#include <limits>
#include <numeric>
#include <vector>

// Segment Tree (0-indexed, [l, r))
// 事前条件:
//   - (S, op, e) がモノイドであること（結合律と単位元 e() を満たすこと）
//   - max_right / min_left では f(e()) == true かつ f に単調性があること
// 計算量:
//   - 構築: 時間 O(N), 空間 O(N)
//   - set, prod, max_right, min_left: 時間 O(log N)
//   - get, all_prod: 時間 O(1)
template <class S, auto op, auto e>
struct SegTree {
    SegTree() : SegTree(0) {}

    explicit SegTree(long n) : n_(n) {
        assert(n >= 0);
        size_ = static_cast<long>(std::bit_ceil(static_cast<unsigned long>(n_)));
        d_.assign(2 * size_, e());
    }

    explicit SegTree(const std::vector<S>& v) : n_(std::ssize(v)) {
        size_ = static_cast<long>(std::bit_ceil(static_cast<unsigned long>(n_)));
        d_.assign(2 * size_, e());
        for (long i = 0; i < n_; ++i)
            d_[size_ + i] = v[i];
        for (long i = size_ - 1; i >= 1; --i)
            update(i);
    }

    void set(long p, S x) {
        assert(0 <= p && p < n_);
        p += size_;
        d_[p] = x;
        for (p >>= 1; p >= 1; p >>= 1)
            update(p);
    }

    S get(long p) const {
        assert(0 <= p && p < n_);
        return d_[p + size_];
    }

    S prod(long l, long r) const {
        assert(0 <= l && l <= r && r <= n_);
        S sml = e(), smr = e();
        l += size_;
        r += size_;
        while (l < r) {
            if (l & 1) sml = op(sml, d_[l++]);
            if (r & 1) smr = op(d_[--r], smr);
            l >>= 1;
            r >>= 1;
        }
        return op(sml, smr);
    }

    S all_prod() const { return d_[1]; }

    template <class F>
    long max_right(long l, F f) const {
        assert(0 <= l && l <= n_);
        assert(f(e()));
        if (l == n_) return n_;
        l += size_;
        S sm = e();
        do {
            while ((l & 1) == 0)
                l >>= 1;
            if (!f(op(sm, d_[l]))) {
                while (l < size_) {
                    l = 2 * l;
                    if (f(op(sm, d_[l]))) {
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

    template <class F>
    long min_left(long r, F f) const {
        assert(0 <= r && r <= n_);
        assert(f(e()));
        if (r == 0) return 0;
        r += size_;
        S sm = e();
        do {
            --r;
            while (r > 1 && (r & 1))
                r >>= 1;
            if (!f(op(d_[r], sm))) {
                while (r < size_) {
                    r = 2 * r + 1;
                    if (f(op(d_[r], sm))) {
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
        std::cerr << "SegTree (n=" << n_ << "): [";
        for (long i = 0; i < n_; ++i) {
            if (i > 0) std::cerr << ", ";
            std::cerr << d_[size_ + i];
        }
        std::cerr << "]\n";
#endif
    }

   private:
    long n_;
    long size_;
    std::vector<S> d_;

    void update(long k) { d_[k] = op(d_[2 * k], d_[2 * k + 1]); }
};

namespace internal::seg_ops {

template <class T>
struct Min {
    static constexpr T op(T a, T b) { return std::min(a, b); }
    static constexpr T e() { return std::numeric_limits<T>::max(); }
};

template <class T>
struct Max {
    static constexpr T op(T a, T b) { return std::max(a, b); }
    static constexpr T e() { return std::numeric_limits<T>::lowest(); }
};

template <class T>
struct Add {
    static constexpr T op(T a, T b) { return a + b; }
    static constexpr T e() { return T{0}; }
};

template <class T>
struct Gcd {
    static constexpr T op(T a, T b) { return std::gcd(a, b); }
    static constexpr T e() { return T{0}; }
};

template <class T>
struct BitXor {
    static constexpr T op(T a, T b) { return a ^ b; }
    static constexpr T e() { return T{0}; }
};

template <class T>
struct BitAnd {
    static constexpr T op(T a, T b) { return a & b; }
    static constexpr T e() { return ~T{0}; }
};

template <class T>
struct BitOr {
    static constexpr T op(T a, T b) { return a | b; }
    static constexpr T e() { return T{0}; }
};

}  // namespace internal::seg_ops

// 頻出 Segment Tree エイリアス (デフォルト型: long)
template <class T = long>
using RangeMin = SegTree<T, internal::seg_ops::Min<T>::op, internal::seg_ops::Min<T>::e>;

template <class T = long>
using RangeMax = SegTree<T, internal::seg_ops::Max<T>::op, internal::seg_ops::Max<T>::e>;

template <class T = long>
using RangeSum = SegTree<T, internal::seg_ops::Add<T>::op, internal::seg_ops::Add<T>::e>;

template <class T = long>
using RangeGcd = SegTree<T, internal::seg_ops::Gcd<T>::op, internal::seg_ops::Gcd<T>::e>;

template <class T = long>
using RangeXor = SegTree<T, internal::seg_ops::BitXor<T>::op, internal::seg_ops::BitXor<T>::e>;

template <class T = long>
using RangeAnd = SegTree<T, internal::seg_ops::BitAnd<T>::op, internal::seg_ops::BitAnd<T>::e>;

template <class T = long>
using RangeOr = SegTree<T, internal::seg_ops::BitOr<T>::op, internal::seg_ops::BitOr<T>::e>;
