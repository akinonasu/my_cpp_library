#pragma once

#include <cassert>
#include <vector>

// 重みなし有向グラフの隣接リスト。頂点は [0, n)。
// add_edge は償却 O(1)。追加順・多重辺・自己ループをそのまま保持する。
class DirectedGraph {
   public:
    explicit DirectedGraph(int n) {
        assert(n >= 0);
        adj_.resize(n);
    }

    int size() const { return int(adj_.size()); }

    void add_edge(int from, int to) {
        assert(0 <= from && from < size());
        assert(0 <= to && to < size());
        adj_[from].push_back(to);
    }

    // 隣接リストをコピーせず、読み取り専用の参照で渡す。
    const std::vector<std::vector<int>>& adj() const { return adj_; }

   private:
    std::vector<std::vector<int>> adj_;
};
