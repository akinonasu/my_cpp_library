#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <iostream>
#include <vector>
#include "monoid.hpp"

// 静的な配列の区間積。op は結合的、e() は単位元。可換性・冪等性は不要。
// 各演算 O(1) として構築・空間 O(n log(n+1))、get, prod, all_prod は O(1)。空区間は e()。
template <class S, auto op, auto e>
struct DisjointSparseTable {
    explicit DisjointSparseTable(const std::vector<S>& a) : n_(int(a.size())) {
        int levels = std::bit_width(unsigned(std::max(0, n_ - 1)));
        table_.assign(std::max(1, levels), a);
        // 長さ 2^(k+1) のブロックごとに、中央から左右へ積を作る。k = 0 は元の配列。
        for (int k = 1; k < levels; ++k) {
            auto& row = table_[k];
            int half = 1 << k;
            for (long mid = half; mid < n_; mid += 2L * half) {
                int m = int(mid), r = int(std::min(long(n_), mid + half));
                for (int i = m - 2; i >= m - half; --i) row[i] = op(a[i], row[i + 1]);
                for (int i = m + 1; i < r; ++i) row[i] = op(row[i - 1], a[i]);
            }
        }
    }

    int size() const { return n_; }

    S get(int i) const {
        assert(0 <= i && i < n_);
        return table_[0][i];
    }

    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r) return e();
        if (l + 1 == r) return get(l);
        int k = std::bit_width(unsigned(l ^ (r - 1))) - 1;
        return op(table_[k][l], table_[k][r - 1]);
    }

    S all_prod() const { return prod(0, n_); }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < n_; ++i) {
            if (i) std::cerr << ' ';
            std::cerr << get(i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    int n_;
    std::vector<std::vector<S>> table_;
};

// 例: MonoidDisjointSparseTable<monoid::Xor<>>。自作の M も S, op, e を定義すれば使える。
template <class M>
using MonoidDisjointSparseTable = DisjointSparseTable<typename M::S, M::op, M::e>;
