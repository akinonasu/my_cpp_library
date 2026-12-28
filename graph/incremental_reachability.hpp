#pragma once
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// 有向辺と始点を追加し、いずれかの始点から到達できる頂点を管理する。削除は不可。
// 頂点は [0,n)。初期状態に始点はなく、自己辺・多重辺・始点の重複も可。
// 初期辺を含めて m 本、始点追加 s 回として構築 O(n+m)、更新は合計 O(n+m+s)、各参照 O(1)、空間 O(n+m)。
struct IncrementalReachability {
    explicit IncrementalReachability(int n) {
        assert(n >= 0);
        pending_.resize(n);
        seen_.resize(n);
        order_.reserve(n);
    }

    explicit IncrementalReachability(const std::vector<std::vector<int>>& g)
        : pending_(g), seen_(g.size()) {
        order_.reserve(g.size());
    }

    explicit IncrementalReachability(std::vector<std::vector<int>>&& g)
        : pending_(std::move(g)), seen_(pending_.size()) {
        order_.reserve(pending_.size());
    }

    int size() const { return int(seen_.size()); }
    int count() const { return int(order_.size()); }

    bool reachable(int v) const {
        assert(0 <= v && v < size());
        return seen_[v];
    }

    // 初到達順（最短距離順ではない）。更新前の count() を i とすると [i,count()) が新規分。
    const std::vector<int>& order() const { return order_; }

    void add_source(int s) {
        assert(0 <= s && s < size());
        int first = count();
        discover(s);
        // 新規分をそのままキューに使う。保留した辺は始点に初めて届いたときだけ調べる。
        for (int i = first; i < count(); ++i) {
            int u = order_[i];
            for (int v : pending_[u]) discover(v);
            pending_[u].clear();
        }
    }

    void add_edge(int u, int v) {
        assert(0 <= u && u < size() && 0 <= v && v < size());
        if (reachable(u)) {
            add_source(v);
        } else {
            pending_[u].push_back(v);
        }
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < count(); ++i) {
            if (i > 0) std::cerr << ' ';
            std::cerr << order_[i];
        }
        std::cerr << "]\n";
#endif
    }

   private:
    std::vector<std::vector<int>> pending_;
    std::vector<char> seen_;
    std::vector<int> order_;

    void discover(int v) {
        assert(0 <= v && v < size());
        if (seen_[v]) return;
        seen_[v] = true;
        order_.push_back(v);
    }
};
