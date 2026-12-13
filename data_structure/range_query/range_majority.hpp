#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

// 静的な列の [l, r) で過半数を占める値の区間内の最初の添字。空区間・該当なしは -1。
// T の < は狭義弱順序。n = a.size() は int に収まること。
// 比較 O(1) として構築 O(n log(n+2))、query O(log(n+2))、空間 O(n)。更新不可。
template <class T>
struct RangeMajority {
    explicit RangeMajority(const std::vector<T>& a)
        : n_(int(a.size())), order_(n_), tree_(2L * n_) {
#ifdef LOCAL
        values_ = a;
#endif
        // 各値の出現位置を昇順で order_ の連続領域に置く。
        std::iota(order_.begin(), order_.end(), 0);
        std::sort(order_.begin(), order_.end(), [&](int i, int j) {
            if (a[i] < a[j]) return true;
            if (a[j] < a[i]) return false;
            return i < j;
        });
        for (int k = 0; k < n_; ++k) {
            if (k == 0 || a[order_[k - 1]] < a[order_[k]]) start_.push_back(k);
            tree_[long(n_) + order_[k]] = {int(start_.size()) - 1, 1};
        }
        start_.push_back(n_);
        for (int i = n_ - 1; i > 0; --i) {
            tree_[i] = cancel(tree_[2L * i], tree_[2L * i + 1]);
        }
    }

    int size() const { return n_; }

    int query(int l, int r) const {
        assert(0 <= l && l <= r && r <= n_);
        Vote v;
        for (long x = long(n_) + l, y = long(n_) + r; x < y; x >>= 1, y >>= 1) {
            if (x & 1) v = cancel(v, tree_[x++]);
            if (y & 1) v = cancel(v, tree_[--y]);
        }
        if (v.count == 0) return -1;
        auto first = order_.begin() + start_[v.id], last = order_.begin() + start_[v.id + 1];
        auto it = std::lower_bound(first, last, l);
        return std::lower_bound(it, last, r) - it > (r - l) / 2 ? *it : -1;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < n_; ++i) {
            if (i) std::cerr << ' ';
            std::cerr << values_[i];
        }
        std::cerr << "]\n";
#endif
    }

private:
    struct Vote {
        int id = -1, count = 0;
    };

    // Boyer–Moore 法。相異なる値を対で消す。結合順によらず過半数の値は残るが、
    // 過半数でない候補も残り得るので、最後に出現回数を確かめる。
    static Vote cancel(Vote a, Vote b) {
        if (a.id == b.id) return {a.id, a.count + b.count};
        if (a.count < b.count) return {b.id, b.count - a.count};
        return {a.id, a.count - b.count};
    }

    int n_;
    std::vector<int> order_, start_;
    std::vector<Vote> tree_;
#ifdef LOCAL
    std::vector<T> values_;
#endif
};
