#pragma once
#include <bit>
#include <cassert>
#include <iostream>
#include <vector>
#include "sparse_table.hpp"

// 静的な h 行 w 列の矩形積。[r1, r2) × [c1, c2) が空なら e()。各行は同じ長さ。
// op は結合的・可換・冪等で単位元が e()。演算・コピーは O(1)、h, w は int の範囲。
// 構築・空間 O((h+1)(w+1) log(h+2) log(w+2))、get・prod・all_prod は O(1)。
// 有効な長方形だけを保持するが、1000 × 1000 では int で約 308 MiB 必要。
template <class S, auto op, auto e>
struct SparseTable2D {
    explicit SparseTable2D(const std::vector<std::vector<S>>& a)
        : h_(int(a.size())), w_(h_ ? int(a[0].size()) : 0), cols_(std::bit_width(unsigned(w_))) {
        int rows = std::bit_width(unsigned(h_));
        table_.resize(rows * cols_);
        for (int i = 0; i < h_; ++i) assert(int(a[i].size()) == w_);
        if (w_ == 0) return;
        table_[0].reserve(long(h_) * w_);
        for (const auto& row : a) table_[0].insert(table_[0].end(), row.begin(), row.end());

        // (i, j) の表には高さ 2^i、幅 2^j の矩形を左上の位置順に格納する。
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols_; ++j) {
                if (i == 0 && j == 0) continue;
                int k = i * cols_ + j;
                int h = h_ - (1 << i) + 1, w = w_ - (1 << j) + 1;
                // 横に伸ばせるなら左右を、そうでなければ上下を合わせる。
                const auto& prev = table_[k - (j ? 1 : cols_)];
                int stride = j ? w + (1 << (j - 1)) : w;
                long step = j ? 1 << (j - 1) : long(w) << (i - 1);
                auto& dst = table_[k];
                dst.reserve(long(h) * w);
                for (int r = 0; r < h; ++r) {
                    for (int c = 0; c < w; ++c) {
                        long p = long(r) * stride + c;
                        dst.push_back(op(prev[p], prev[p + step]));
                    }
                }
            }
        }
    }

    int height() const { return h_; }
    int width() const { return w_; }

    S get(int r, int c) const {
        assert(0 <= r && r < h_ && 0 <= c && c < w_);
        return table_[0][long(r) * w_ + c];
    }

    S prod(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= h_ && 0 <= c1 && c1 <= c2 && c2 <= w_);
        if (r1 == r2 || c1 == c2) return e();
        int i = std::bit_width(unsigned(r2 - r1)) - 1;
        int j = std::bit_width(unsigned(c2 - c1)) - 1;
        const auto& t = table_[i * cols_ + j];
        int w = w_ - (1 << j) + 1;
        r2 -= 1 << i;
        c2 -= 1 << j;
        auto at = [&](int r, int c) { return t[long(r) * w + c]; };
        return op(op(at(r1, c1), at(r1, c2)), op(at(r2, c1), at(r2, c2)));
    }

    S all_prod() const { return prod(0, 0, h_, w_); }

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
    int h_, w_, cols_;
    std::vector<std::vector<S>> table_;
};

template <class T = long>
using SparseMin2D = SparseTable2D<T, internal::SparseTableOps<T>::min, internal::SparseTableOps<T>::upper>;

template <class T = long>
using SparseMax2D = SparseTable2D<T, internal::SparseTableOps<T>::max, internal::SparseTableOps<T>::lower>;

// 要素は非負整数。
template <class T = long>
using SparseGcd2D = SparseTable2D<T, internal::SparseTableOps<T>::gcd, internal::SparseTableOps<T>::zero>;
