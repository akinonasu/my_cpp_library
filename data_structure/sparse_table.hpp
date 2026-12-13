#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

// 静的な配列の区間積。op は結合的かつ冪等（op(x,x) == x）、e() は単位元。
// 構築・空間 O(n log(n+1))、get, prod, all_prod は O(1)。空区間は e()。
template <class S, auto op, auto e>
struct SparseTable {
    explicit SparseTable(const std::vector<S>& a) : n_(int(a.size())) {
        int levels = std::bit_width(unsigned(n_));
        table_.resize(levels);
        if (n_ == 0) return;
        table_[0] = a;
        for (int k = 1; k < levels; ++k) {
            int half = 1 << (k - 1);
            const auto& prev = table_[k - 1];
            table_[k].reserve(n_ - 2 * half + 1);
            for (int i = 0; i <= n_ - 2 * half; ++i)
                table_[k].push_back(op(prev[i], prev[i + half]));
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
        int k = std::bit_width(unsigned(r - l)) - 1;
        return op(table_[k][l], table_[k][r - (1 << k)]);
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

namespace internal {

template <class T>
struct SparseTableOps {
    static T min(T x, T y) { return std::min(x, y); }
    static T max(T x, T y) { return std::max(x, y); }
    static T gcd(T x, T y) { return std::gcd(x, y); }
    static T upper() { return std::numeric_limits<T>::max(); }
    static T lower() { return std::numeric_limits<T>::lowest(); }
    static T zero() { return T{}; }
};

}  // namespace internal

template <class T = long>
using SparseMin = SparseTable<T, internal::SparseTableOps<T>::min, internal::SparseTableOps<T>::upper>;

template <class T = long>
using SparseMax = SparseTable<T, internal::SparseTableOps<T>::max, internal::SparseTableOps<T>::lower>;

// 要素は非負整数。
template <class T = long>
using SparseGcd = SparseTable<T, internal::SparseTableOps<T>::gcd, internal::SparseTableOps<T>::zero>;
