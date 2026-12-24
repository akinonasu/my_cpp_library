#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

#include "../data_structure/fenwick_tree.hpp"

// 固定した列の窓を [l, r) に移し、窓内の転倒数（i < j かつ a[j] < a[i] の組数）を返す。
// 初期状態は [0, 0)。空区間は 0。T の < は狭義弱順序、n = a.size() は int に収まること。
// 比較 O(1) として構築 O(n log(n+1))、空間 O(n)。元の列の参照は保持しない。
// 窓の両端の移動距離の和 d、異なる値の数 σ に対して move_to は O(1+d log(σ+1))。
struct InversionWindow {
    template <class T>
    explicit InversionWindow(const std::vector<T>& a) : rank_(a.size()) {
        int n = int(a.size());
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });

        int kinds = 0;
        for (int k = 0; k < n; ++k) {
            if (k == 0 || a[order[k - 1]] < a[order[k]]) ++kinds;
            rank_[order[k]] = kinds - 1;
        }
        freq_ = FenwickTree<int>(kinds);
    }

    long move_to(int l, int r) {
        assert(0 <= l && l <= r && r <= int(rank_.size()));
        // 先に広げてから狭めると、交わらない窓へ移す場合も途中の窓が空より小さくならない。
        // 左端はそれより小さい値、右端はそれより大きい値の個数だけ寄与する。
        while (l_ > l) {
            int x = rank_[--l_];
            inv_ += freq_.sum(x);
            freq_.add(x, 1);
        }
        while (r_ < r) {
            int x = rank_[r_];
            inv_ += r_ - l_ - freq_.sum(x + 1);
            freq_.add(x, 1);
            ++r_;
        }
        while (l_ < l) {
            int x = rank_[l_++];
            inv_ -= freq_.sum(x);
            freq_.add(x, -1);
        }
        while (r_ > r) {
            int x = rank_[r_ - 1];
            inv_ -= r_ - l_ - freq_.sum(x + 1);
            freq_.add(x, -1);
            --r_;
        }
        return inv_;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[' << l_ << ", " << r_ << "): " << inv_ << '\n';
#endif
    }

   private:
    std::vector<int> rank_;
    FenwickTree<int> freq_;
    int l_ = 0, r_ = 0;
    long inv_ = 0;
};
