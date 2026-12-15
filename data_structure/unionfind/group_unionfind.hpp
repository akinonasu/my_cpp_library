#pragma once
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// 非可換群にも使えるポテンシャル付き Union-Find。a[v] = a[u] * w の制約を追加する。
// 頂点は [0, n)。T は等値比較可能な群の元で、op(x, y) は積 x*y、e() は単位元、inv(x) は逆元。
// 群演算が O(1) なら構築・空間 O(n)、count は O(1)、その他の操作は償却 O(α(n))（dump を除く）。
template <class T, auto op, auto e, auto inv>
struct GroupUnionFind {
    explicit GroupUnionFind(int n = 0) : parent_(n, -1), delta_(n, e()), count_(n) { assert(n >= 0); }

    int leader(int u) {
        assert(0 <= u && u < int(parent_.size()));
        int p = parent_[u];
        if (p < 0) return u;
        if (parent_[p] < 0) return p;
        int r = leader(p);
        delta_[u] = op(delta_[p], delta_[u]);
        return parent_[u] = r;
    }

    bool same(int u, int v) { return leader(u) == leader(v); }
    int size(int u) { return -parent_[leader(u)]; }
    int count() const { return count_; }

    // 根 r を基準とした a[r]^{-1} * a[u] を返す。
    T weight(int u) {
        leader(u);
        return delta_[u];
    }

    // 同じ成分にある 2 頂点の a[u]^{-1} * a[v] を返す。
    T diff(int u, int v) {
        assert(same(u, v));
        return op(inv(weight(u)), weight(v));
    }

    // a[v] = a[u] * w と矛盾しなければ、既に同じ成分でも true。矛盾する制約は無視して false。
    bool merge(int u, int v, T w) {
        int ru = leader(u);
        int rv = leader(v);
        w = op(delta_[u], w);
        if (ru == rv) return w == delta_[v];
        // a[ru]^{-1} * a[rv] = delta[u] * w * delta[v]^{-1}
        w = op(w, inv(delta_[v]));
        if (parent_[ru] > parent_[rv]) {
            std::swap(ru, rv);
            w = inv(w);
        }
        parent_[ru] += parent_[rv];
        parent_[rv] = ru;
        delta_[rv] = w;
        --count_;
        return true;
    }

    void dump() const {
#ifdef LOCAL
        int n = int(parent_.size());
        std::vector<std::vector<int>> groups(n);
        for (int i = 0; i < n; ++i) {
            int r = i;
            while (parent_[r] >= 0) r = parent_[r];
            groups[r].push_back(i);
        }
        for (const auto& group : groups) {
            if (group.empty()) continue;
            std::cerr << '[';
            for (int i = 0; i < int(group.size()); ++i) {
                if (i) std::cerr << ' ';
                std::cerr << group[i];
            }
            std::cerr << "]\n";
        }
#endif
    }

   private:
    std::vector<int> parent_;
    std::vector<T> delta_; // 親 p に対する a[p]^{-1} * a[u]。根では単位元。
    int count_;
};
