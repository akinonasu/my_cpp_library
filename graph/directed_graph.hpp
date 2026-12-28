#pragma once

#include <cassert>
#ifdef LOCAL
#include <iostream>
#endif
#include <utility>
#include <vector>

// 重みなし有向グラフの隣接リスト。頂点は [0, n)。
// 構築・空間 O(n+m)、add_edge は償却 O(1)、size, adj は O(1)。
// 追加順・多重辺・自己ループをそのまま保持する。
class DirectedGraph {
   public:
    explicit DirectedGraph(int n) {
        assert(n >= 0);
        adj_.resize(n);
    }

    explicit DirectedGraph(const std::vector<std::vector<int>>& g) : adj_(g) {}
    explicit DirectedGraph(std::vector<std::vector<int>>&& g) : adj_(std::move(g)) {}

    int size() const { return int(adj_.size()); }

    void add_edge(int from, int to) {
        assert(0 <= from && from < size());
        assert(0 <= to && to < size());
        adj_[from].push_back(to);
    }

    // 隣接リストをコピーせず、読み取り専用の参照で渡す。
    const std::vector<std::vector<int>>& adj() const { return adj_; }

    void dump() const {
#ifdef LOCAL
        for (int u = 0; u < size(); ++u) {
            std::cerr << u << ':';
            for (int v : adj_[u]) std::cerr << ' ' << v;
            std::cerr << '\n';
        }
#endif
    }

   private:
    std::vector<std::vector<int>> adj_;
};
