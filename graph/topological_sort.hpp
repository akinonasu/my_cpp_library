#pragma once
#include <cassert>
#include <functional>
#include <queue>
#include <utility>
#include <vector>
#include "directed_graph.hpp"

// 有向グラフのトポロジカル順を {true, 頂点列} で返す。閉路があれば {false, {}}、空なら {true, {}}。
// 頂点は [0, n)。時間 O(n+m)、lexicographic が真なら辞書順最小を O(m+n log(n+1)) で求める。
// 追加空間 O(n)。多重辺・自己ループも扱える。
inline std::pair<bool, std::vector<int>> topological_sort(const std::vector<std::vector<int>>& g,
                                                          bool lexicographic = false) {
    int n = int(g.size());
    std::vector<int> indegree(n), order;
    for (const auto& adj : g) {
        for (int u : adj) {
            assert(0 <= u && u < n);
            ++indegree[u];
        }
    }

    std::priority_queue<int, std::vector<int>, std::greater<int>> heap;
    auto push = [&](int v) {
        if (lexicographic) heap.push(v);
        else order.push_back(v);
    };
    for (int v = 0; v < n; ++v) {
        if (indegree[v] == 0) push(v);
    }
    for (int i = 0; i < n; ++i) {
        if (lexicographic && !heap.empty()) {
            order.push_back(heap.top());
            heap.pop();
        }
        if (i == int(order.size())) return {false, {}};
        for (int u : g[order[i]]) {
            if (--indegree[u] == 0) push(u);
        }
    }
    return {true, std::move(order)};
}
