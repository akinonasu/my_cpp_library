#pragma once
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// x[u] XOR x[v] = w (w は 0 または 1) を追加し、成分ごとに矛盾を管理する。
// n 頂点、履歴の最大長 q は int に収まること。構築 O(n)、空間 O(n+q)。
// merge は償却 O(log(n+2))、頂点を指定する問い合わせは O(log(n+2))。
// snapshot・undo・count・全体の consistent は O(1)、rollback は戻す制約数に比例。
struct RollbackParityUnionFind {
    explicit RollbackParityUnionFind(int n = 0)
        : parent_(n, -1), xor_(n), bad_(n), count_(n) { assert(n >= 0); }

    int leader(int u) const { return find(u).first; }
    bool same(int u, int v) const { return leader(u) == leader(v); }
    int size(int u) const { return -parent_[leader(u)]; }
    int count() const { return count_; }
    bool consistent() const { return conflicts_ == 0; }
    bool consistent(int u) const { return bad_[leader(u)] == 0; }

    // 同一成分で矛盾がなければ x[u] XOR x[v]、未連結または成分内に矛盾があれば -1。
    int parity(int u, int v) const {
        auto [a, x] = find(u);
        auto [b, y] = find(v);
        return a == b && !bad_[a] ? (x ^ y) : -1;
    }

    // 制約を必ず 1 件記録し、追加後に u, v の成分に矛盾がなければ true。
    bool merge(int u, int v, int w) {
        assert(0 <= w && w <= 1 && history_.size() < std::numeric_limits<int>::max());
        auto [a, x] = find(u);
        auto [b, y] = find(v);
        int d = x ^ y ^ w;
        if (a == b) {
            history_.push_back({a, a, d});
            bad_[a] += d;
            conflicts_ += d;
        } else {
            if (parent_[a] > parent_[b]) std::swap(a, b);
            history_.push_back({a, b, parent_[b]});
            parent_[a] += parent_[b];
            parent_[b] = a;
            xor_[b] = d;
            bad_[a] += bad_[b];
            --count_;
        }
        return !bad_[a];
    }

    void undo() {
        assert(!history_.empty());
        auto [a, b, old] = history_.back();
        history_.pop_back();
        if (a == b) {
            bad_[a] -= old;
            conflicts_ -= old;
        } else {
            parent_[a] -= old;
            parent_[b] = old;
            xor_[b] = 0;
            bad_[a] -= bad_[b];
            ++count_;
        }
    }

    // 現在の履歴上の位置。巻き戻して捨てた分岐には戻れない。
    int snapshot() const { return int(history_.size()); }

    void rollback(int t) {
        assert(0 <= t && t <= snapshot());
        while (snapshot() > t) undo();
    }

    void dump() const {
#ifdef LOCAL
        int n = int(parent_.size());
        std::vector<std::vector<int>> groups(n);
        for (int v = 0; v < n; ++v) groups[leader(v)].push_back(v);
        for (int a = 0; a < n; ++a) {
            if (groups[a].empty()) continue;
            std::cerr << (bad_[a] ? "conflict [" : "[");
            for (int v : groups[a]) std::cerr << ' ' << v;
            std::cerr << " ]\n";
        }
#endif
    }

   private:
    struct Change {
        int a, b, old;  // a == b なら矛盾の増分、それ以外は b の元の parent_
    };
    std::vector<int> parent_, xor_, bad_;
    int count_, conflicts_ = 0;
    std::vector<Change> history_;

    // 根と、根までの XOR。undo のため経路圧縮はしない。
    std::pair<int, int> find(int u) const {
        assert(0 <= u && u < int(parent_.size()));
        int x = 0;
        while (parent_[u] >= 0) {
            x ^= xor_[u];
            u = parent_[u];
        }
        return {u, x};
    }
};
