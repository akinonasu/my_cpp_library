#pragma once
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

#include "ordered_set.hpp"

// 一点更新しながら [l, r) の過半数を占める値の区間内の最初の添字を返す。空区間・該当なしは -1。
// T はデフォルト構築・コピーが可能で、< は狭義弱順序。n = a.size() は int に収まること。
// T の操作を O(1) として構築 O(n log(n+2))、set 償却 O(log(n+2))、query O(log(n+2))、get O(1)、空間 O(n)。
template <class T>
struct DynamicRangeMajority {
    explicit DynamicRangeMajority(const std::vector<T>& a) : n_(int(a.size())), tree_(2L * n_) {
        positions_.reserve(n_);
        for (int i = 0; i < n_; ++i) {
            tree_[long(n_) + i] = {a[i], 1};
            positions_.insert({a[i], i});
        }
        for (int i = n_ - 1; i > 0; --i) pull(i);
    }

    int size() const { return n_; }

    T get(int p) const {
        assert(0 <= p && p < n_);
        return tree_[long(n_) + p].value;
    }

    void set(int p, const T& x) {
        assert(0 <= p && p < n_);
        long i = long(n_) + p;
        positions_.erase({tree_[i].value, p});
        positions_.insert({x, p});
        tree_[i].value = x;
        for (i >>= 1; i; i >>= 1) pull(i);
    }

    int query(int l, int r) const {
        assert(0 <= l && l <= r && r <= n_);
        Vote v;
        for (long x = long(n_) + l, y = long(n_) + r; x < y; x >>= 1, y >>= 1) {
            if (x & 1) v = cancel(v, tree_[x++]);
            if (y & 1) v = cancel(v, tree_[--y]);
        }
        if (v.count == 0) return -1;
        // 候補が過半数とは限らないので、(値, 添字) の順位の差で出現回数を確認する。
        int first = positions_.order_of_key({v.value, l});
        int last = positions_.order_of_key({v.value, r});
        return last - first > (r - l) / 2 ? positions_.kth(first).second : -1;
    }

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
    struct Vote {
        T value{};
        int count = 0;
    };

    // 異なる値を対で消す。演算は結合的でないが、過半数の値はどの順で消しても残る。
    static Vote cancel(const Vote& a, const Vote& b) {
        if (!a.count) return b;
        if (!b.count) return a;
        if (!(a.value < b.value) && !(b.value < a.value)) return {a.value, a.count + b.count};
        if (a.count < b.count) return {b.value, b.count - a.count};
        return {a.value, a.count - b.count};
    }

    void pull(long i) { tree_[i] = cancel(tree_[2 * i], tree_[2 * i + 1]); }

    int n_;
    std::vector<Vote> tree_;
    OrderedSet<std::pair<T, int>> positions_;
};
