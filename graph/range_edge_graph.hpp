#pragma once
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// 点・半開区間の間の有向辺を圧縮する。元の頂点は [0,n)、補助頂点は n 以上。頂点総数は int に収まること。
// 区間が空なら何もしない。区間同士は始点・終点の全組に同じ重みの辺を張る（重なる部分の自己辺も含む）。
// 初期辺 m 本からの構築 O(n+m)。点同士は償却 O(1)、区間を含む追加は償却 O(log(n+2))。
// q 回追加後の頂点数 O(n+q)、空間 O(n+m+q log(n+2))。
// graph() は補助頂点を含む隣接リストへの参照を O(1) で返す。Dijkstra に渡す場合は全コストを非負にする。
struct RangeEdgeGraph {
    explicit RangeEdgeGraph(int n) : n_(n) {
        assert(0 <= n && 3L * n - 2 <= std::numeric_limits<int>::max());
        if (!n) return;
        g_.resize(3L * n - 2);
        // 2 本の木の葉だけを共有する。区間からは下向き、区間へは上向きの辺をたどる。
        for (int child = 2; child < 2 * n; ++child) {
            g_[down(child / 2)].emplace_back(down(child), 0);
            g_[up(child)].emplace_back(up(child / 2), 0);
        }
    }

    // 元の頂点間の {行き先, 重み} を有向辺として取り込む。
    explicit RangeEdgeGraph(const std::vector<std::vector<std::pair<int, long>>>& g)
        : RangeEdgeGraph(int(g.size())) {
        for (int u = 0; u < n_; ++u)
            for (auto [v, cost] : g[u]) add_edge(u, v, cost);
    }

    void add_edge(int from, int to, long cost) {
        assert(0 <= from && from < n_ && 0 <= to && to < n_);
        g_[from].emplace_back(to, cost);
    }

    void add_point_to_range(int from, int l, int r, long cost) {
        assert(0 <= from && from < n_);
        cover(l, r, [&](int i) { g_[from].emplace_back(down(i), cost); });
    }

    void add_range_to_point(int l, int r, int to, long cost) {
        assert(0 <= to && to < n_);
        cover(l, r, [&](int i) { g_[up(i)].emplace_back(to, cost); });
    }

    void add_range_to_range(int l1, int r1, int l2, int r2, long cost) {
        assert(0 <= l1 && l1 <= r1 && r1 <= n_ && 0 <= l2 && l2 <= r2 && r2 <= n_);
        if (l1 == r1 || l2 == r2) return;
        // 追加ごとに専用の中継点を置き、入るときだけコストを払う。
        assert(g_.size() < std::numeric_limits<int>::max());
        int via = int(g_.size());
        g_.emplace_back();
        cover(l1, r1, [&](int i) { g_[up(i)].emplace_back(via, cost); });
        cover(l2, r2, [&](int i) { g_[via].emplace_back(down(i), 0); });
    }

    const auto& graph() const { return g_; }

    void dump() const {
#ifdef LOCAL
        for (int v = 0; v < int(g_.size()); ++v) {
            std::cerr << v << ':';
            for (auto [to, cost] : g_[v]) std::cerr << " (" << to << ", " << cost << ')';
            std::cerr << '\n';
        }
#endif
    }

   private:
    int n_;
    std::vector<std::vector<std::pair<int, long>>> g_;

    // セグ木の添字 [1,n) は内部、[n,2n) は葉。元の頂点に続けて内部頂点を並べる。
    int down(int i) const { return i >= n_ ? i - n_ : n_ + i - 1; }
    int up(int i) const { return i >= n_ ? i - n_ : 2 * n_ - 2 + i; }

    template <class F>
    void cover(int l, int r, F f) const {
        assert(0 <= l && l <= r && r <= n_);
        for (l += n_, r += n_; l < r; l >>= 1, r >>= 1) {
            if (l & 1) f(l++);
            if (r & 1) f(--r);
        }
    }
};
