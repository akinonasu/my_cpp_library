#pragma once
#include <cassert>
#include <iostream>
#include <vector>
#include "../monoid.hpp"

// 密な h 行 w 列の一点代入と矩形積。[r1, r2) × [c1, c2) が空なら e()。
// op は結合的・可換で単位元が e()。冪等性や逆元は不要。各行は同じ長さ、0 <= h, w < 2^30。
// 演算・コピーが O(1) のとき、構築 O(1 + h(w+1))、格納要素数 4hw（各辺を 2 冪に切り上げない）。
// set・prod は O(log(h+2) log(w+2))、get・all_prod は O(1)。
template <class S, auto op, auto e>
struct SegTree2D {
    SegTree2D(int h, int w) : h_(h), w_(w) {
        assert(0 <= h && h < (1 << 30) && 0 <= w && w < (1 << 30));
        data_.assign(4L * h * w, e());
    }

    explicit SegTree2D(const std::vector<std::vector<S>>& a)
        : SegTree2D(int(a.size()), a.empty() ? 0 : int(a[0].size())) {
        // 葉の行で横方向の木を作り、同じ列区間どうしを縦にまとめる。
        for (int i = 0; i < h_; ++i) {
            assert(int(a[i].size()) == w_);
            for (int j = 0; j < w_; ++j) data_[id(i + h_, j + w_)] = a[i][j];
            for (int j = w_ - 1; j > 0; --j) pull_x(i + h_, j);
        }
        for (int i = h_ - 1; i > 0; --i)
            for (int j = 1; j < 2 * w_; ++j) pull_y(i, j);
    }

    int height() const { return h_; }
    int width() const { return w_; }

    void set(int r, int c, S x) {
        assert(0 <= r && r < h_ && 0 <= c && c < w_);
        r += h_;
        c += w_;
        data_[id(r, c)] = x;
        // 更新した列の縦の祖先を直し、それぞれの行で横の祖先だけを更新する。
        for (int i = r >> 1; i; i >>= 1) pull_y(i, c);
        for (int i = r; i; i >>= 1)
            for (int j = c >> 1; j; j >>= 1) pull_x(i, j);
    }

    S get(int r, int c) const {
        assert(0 <= r && r < h_ && 0 <= c && c < w_);
        return data_[id(r + h_, c + w_)];
    }

    S prod(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= h_ && 0 <= c1 && c1 <= c2 && c2 <= w_);
        if (r1 == r2 || c1 == c2) return e();
        S res = e();
        auto fold_row = [&](int i) {
            for (int l = c1 + w_, r = c2 + w_; l < r; l >>= 1, r >>= 1) {
                if (l & 1) res = op(res, data_[id(i, l++)]);
                if (r & 1) res = op(res, data_[id(i, --r)]);
            }
        };
        for (int l = r1 + h_, r = r2 + h_; l < r; l >>= 1, r >>= 1) {
            if (l & 1) fold_row(l++);
            if (r & 1) fold_row(--r);
        }
        return res;
    }

    S all_prod() const { return data_.empty() ? e() : data_[id(1, 1)]; }

    void dump() const {
#ifdef LOCAL
        for (int i = 0; i < h_; ++i) {
            std::cerr << '[';
            for (int j = 0; j < w_; ++j) {
                if (j) std::cerr << ' ';
                std::cerr << get(i, j);
            }
            std::cerr << "]\n";
        }
#endif
    }

   private:
    int h_, w_;
    std::vector<S> data_;

    long id(int i, int j) const { return 2L * w_ * i + j; }
    void pull_x(int i, int j) { data_[id(i, j)] = op(data_[id(i, 2 * j)], data_[id(i, 2 * j + 1)]); }
    void pull_y(int i, int j) { data_[id(i, j)] = op(data_[id(2 * i, j)], data_[id(2 * i + 1, j)]); }
};

// 矩形積は可換モノイドに限る。自作の M では static constexpr bool commutative = true; を明示する。
template <class M>
    requires M::commutative
using MonoidSegTree2D = SegTree2D<typename M::S, M::op, M::e>;

template <class T = long>
using RangeMin2D = SegTree2D<T, monoid::Min<T>::op, monoid::Min<T>::e>;

template <class T = long>
using RangeMax2D = SegTree2D<T, monoid::Max<T>::op, monoid::Max<T>::e>;

template <class T = long>
using RangeSum2D = SegTree2D<T, monoid::Sum<T>::op, monoid::Sum<T>::e>;

template <class T = long>
using RangeGcd2D = SegTree2D<T, monoid::Gcd<T>::op, monoid::Gcd<T>::e>;
