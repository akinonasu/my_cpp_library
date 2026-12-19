#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <iostream>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

#include "../monoid.hpp"

// セグメント木。添字は 0 始まり、区間は半開区間 [l, r)。
// 事前条件:
//   - 0 <= n < 2^30（葉の右端を含めて添字を int で表す）
//   - (S, op, e) がモノイドであること（結合律と単位元 e() を満たすこと）
//   - max_right / min_left では f(e()) == true かつ f に単調性があること
// 計算量:
//   - 構築: 時間 O(N), 空間 O(N)
//   - set, prod, max_right, min_left, first_at_least: 時間 O(log N)
//   - get, all_prod: 時間 O(1)
template <class S, auto op, auto e>
struct SegTree {
   private:
    // std::cmp_less で比較できる標準の符号付き・符号なし整数型。
    template <class T>
    static constexpr bool search_integer_ =
        std::is_same_v<T, signed char> || std::is_same_v<T, unsigned char> ||
        std::is_same_v<T, short> || std::is_same_v<T, unsigned short> ||
        std::is_same_v<T, int> || std::is_same_v<T, unsigned int> ||
        std::is_same_v<T, long> || std::is_same_v<T, unsigned long> ||
        std::is_same_v<T, long long> || std::is_same_v<T, unsigned long long>;

   public:
    SegTree() : SegTree(0) {}

    explicit SegTree(int n) : n_(n) {
        assert(0 <= n && n < (1 << 30));
        size_ = static_cast<int>(std::bit_ceil(static_cast<unsigned>(n_)));
        d_.assign(2L * size_, e());
    }

    explicit SegTree(const std::vector<S>& v) : SegTree(int(v.size())) {
        for (int i = 0; i < n_; ++i)
            d_[size_ + i] = v[i];
        for (int i = size_ - 1; i >= 1; --i)
            update(i);
    }

    void set(int p, S x) {
        assert(0 <= p && p < n_);
        p += size_;
        d_[p] = x;
        for (p >>= 1; p >= 1; p >>= 1)
            update(p);
    }

    S get(int p) const {
        assert(0 <= p && p < n_);
        return d_[p + size_];
    }

    S prod(int l, int r) const {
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
    int max_right(int l, F f) const {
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

    // 整数の RangeMax 用。[l, r) で値が x 以上の最初の添字。なければ r。
    template <class T>
        requires (search_integer_<S> && search_integer_<T> &&
                  std::is_same_v<SegTree, SegTree<S, monoid::Max<S>::op, monoid::Max<S>::e>>)
    int first_at_least(int l, int r, T x) const {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r || !std::cmp_less(e(), x)) return l;
        return std::min(r, max_right(l, [x](S value) { return std::cmp_less(value, x); }));
    }

    template <class F>
    int min_left(int r, F f) const {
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
        std::cerr << "SegTree (n=" << n_ << ')';
        if constexpr (requires { std::cerr << d_[size_]; }) {
            std::cerr << ": [";
            for (int i = 0; i < n_; ++i) {
                if (i > 0) std::cerr << ", ";
                std::cerr << d_[size_ + i];
            }
            std::cerr << ']';
        }
        std::cerr << '\n';
#endif
    }

   private:
    int n_;
    int size_;
    std::vector<S> d_;

    void update(int k) { d_[k] = op(d_[2 * k], d_[2 * k + 1]); }
};

// 例: MonoidSegTree<monoid::Sum<int>>。自作の M も S, op, e を定義すれば使える。
template <class M>
using MonoidSegTree = SegTree<typename M::S, M::op, M::e>;

// 頻出の演算（既定は long）。vector<T> から型推論できるよう、先頭の引数は T を直接指定する。
template <class T = long>
using RangeMin = SegTree<T, monoid::Min<T>::op, monoid::Min<T>::e>;

template <class T = long>
using RangeMax = SegTree<T, monoid::Max<T>::op, monoid::Max<T>::e>;

template <class T = long>
using RangeSum = SegTree<T, monoid::Sum<T>::op, monoid::Sum<T>::e>;

template <class T = long>
using RangeGcd = SegTree<T, monoid::Gcd<T>::op, monoid::Gcd<T>::e>;

template <class T = long>
using RangeXor = SegTree<T, monoid::Xor<T>::op, monoid::Xor<T>::e>;

template <class T = long>
using RangeAnd = SegTree<T, monoid::And<T>::op, monoid::And<T>::e>;

template <class T = long>
using RangeOr = SegTree<T, monoid::Or<T>::op, monoid::Or<T>::e>;
