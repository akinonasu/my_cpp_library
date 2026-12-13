#pragma once
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

// Prim 法で重み付き無向グラフの最小全域森を求める。各辺を両方向に {行き先, 重み} で記録する。
// 負辺・多重辺・自己ループも可。総コストは long に収まること。空ならコスト・成分数ともに 0。
// 時間 O(n+m log(m+2))、追加空間 O(n+m)。
struct MinimumSpanningForest {
    long cost = 0;
    int components = 0;
    std::vector<std::tuple<int, int, long>> edges;  // 採用した {from, to, cost}
};

inline MinimumSpanningForest minimum_spanning_forest(const std::vector<std::vector<std::pair<int, long>>>& g) {
    int n = int(g.size());
    using Edge = std::tuple<long, int, int>;
    std::priority_queue<Edge, std::vector<Edge>, std::greater<Edge>> q;
    std::vector<char> used(n);
    MinimumSpanningForest res;
    __int128_t total = 0;
    for (int s = 0; s < n; ++s) {
        if (used[s]) continue;
        ++res.components;
        q.emplace(0, -1, s);
        while (!q.empty()) {
            auto [cost, p, v] = q.top();
            q.pop();
            if (used[v]) continue;
            used[v] = true;
            total += cost;
            if (p != -1) res.edges.emplace_back(p, v, cost);
            for (auto [u, w] : g[v]) {
                assert(0 <= u && u < n);
                if (!used[u]) q.emplace(w, v, u);
            }
        }
    }
    assert(std::numeric_limits<long>::min() <= total && total <= std::numeric_limits<long>::max());
    res.cost = long(total);
    return res;
}

// 同じ入力・計算量で最小全域木の {成否, コスト} を返す。空または非連結なら {false, 0}。
inline std::pair<bool, long> minimum_spanning_tree(const std::vector<std::vector<std::pair<int, long>>>& g) {
    auto forest = minimum_spanning_forest(g);
    if (forest.components != 1) return {false, 0};
    return {true, forest.cost};
}
