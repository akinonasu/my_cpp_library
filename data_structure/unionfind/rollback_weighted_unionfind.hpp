#pragma once
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// x[v] - x[u] = w を追加し、成分ごとの矛盾と差を管理する。w は long、差は符号付き 128 bit。
// 頂点数 n と最大履歴長 q は int に収まること。構築 O(n)、空間 O(n+q)。
// merge は償却 O(log(n+2))、頂点を指定する問い合わせは O(log(n+2))。
// count・全体の consistent・snapshot・undo は O(1)、rollback は戻す制約数に比例。
struct RollbackWeightedUnionFind {
    explicit RollbackWeightedUnionFind(int n = 0) : parent_(n, -1), bad_(n), delta_(n), count_(n) {
        assert(n >= 0);
    }

    int leader(int u) const { return find(u).first; }
    int size(int u) const { return -parent_[leader(u)]; }
    bool same(int u, int v) const { return leader(u) == leader(v); }
    int count() const { return count_; }
    bool consistent() const { return conflicts_ == 0; }
    bool consistent(int u) const { return bad_[leader(u)] == 0; }

    // 未連結または成分内に矛盾があれば {false, 0}、それ以外は {true, x[v] - x[u]}。
    std::pair<bool, __int128_t> diff(int u, int v) const {
        auto [a, x] = find(u);
        auto [b, y] = find(v);
        if (a != b || bad_[a]) return {false, 0};
        return {true, y - x};
    }

    // 同じ制約や矛盾する制約も 1 件として記録する。追加後の対象成分が無矛盾なら true。
    bool merge(int u, int v, long w) {
        assert(history_.size() < std::numeric_limits<int>::max());
        auto [a, x] = find(u);
        auto [b, y] = find(v);
        __int128_t d = x + w - y; // x[b] - x[a] に必要な値
        if (a == b) {
            int conflict = d != 0;
            history_.push_back({a, a, conflict});
            bad_[a] += conflict;
            conflicts_ += conflict;
        } else {
            if (parent_[a] > parent_[b]) {
                std::swap(a, b);
                d = -d;
            }
            history_.push_back({a, b, parent_[b]});
            parent_[a] += parent_[b];
            parent_[b] = a;
            delta_[b] = d;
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
            delta_[b] = 0;
            bad_[a] -= bad_[b];
            ++count_;
        }
    }

    // 現在の履歴の長さ。巻き戻して捨てた分岐には戻れない。
    int snapshot() const { return int(history_.size()); }

    void rollback(int t) {
        assert(0 <= t && t <= snapshot());
        while (snapshot() > t) undo();
    }

    void dump() const {
#ifdef LOCAL
        int n = int(parent_.size());
        std::vector<std::vector<int>> groups(n);
        for (int i = 0; i < n; ++i) groups[leader(i)].push_back(i);
        for (int i = 0; i < n; ++i) {
            if (groups[i].empty()) continue;
            std::cerr << (bad_[i] ? "conflict [" : "[");
            for (int v : groups[i]) std::cerr << ' ' << v;
            std::cerr << " ]\n";
        }
#endif
    }

   private:
    struct Change {
        int a, b, old; // a == b なら矛盾の増分、それ以外は b の元の parent_
    };
    std::vector<int> parent_, bad_;
    std::vector<__int128_t> delta_;
    int count_, conflicts_ = 0;
    std::vector<Change> history_;

    // 根と、根を基準にしたポテンシャル。巻き戻しのため経路圧縮はしない。
    std::pair<int, __int128_t> find(int u) const {
        assert(0 <= u && u < int(parent_.size()));
        __int128_t x = 0;
        while (parent_[u] >= 0) {
            x += delta_[u];
            u = parent_[u];
        }
        return {u, x};
    }
};
