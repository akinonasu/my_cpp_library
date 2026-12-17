#pragma once
#include <cassert>
#include <utility>
#include <vector>
#include "bipartite_matching.hpp"

// 二部グラフの最大独立集合または最小頂点被覆を 1 つ、{左の頂点列, 右の頂点列} として各々昇順で返す。
// g は左から右への隣接リスト。左右は別々に 0 始まりで、右の頂点数は right_size >= 0。多重辺・空の側も可。
// 両側の総頂点数 n、辺数 m として各関数の時間 O((n+m)√n)、追加空間 O(n)。再帰は使わない。
namespace internal {
inline std::pair<std::vector<int>, std::vector<int>> bipartite_vertex_set(const std::vector<std::vector<int>>& g, int right_size, bool cover) {
    assert(right_size >= 0);
    int n = int(g.size());
    std::vector<char> seen_left(n, true), seen_right(right_size);
    std::vector<int> mate(right_size, -1), queue;
    for (auto [u, v] : bipartite_matching(g, right_size)) {
        seen_left[u] = false;
        mate[v] = u;
    }

    // 未マッチの左頂点から交互路をたどる。右頂点に初めて着いたときだけ、その相手に進む。
    for (int u = 0; u < n; ++u) {
        if (seen_left[u]) queue.push_back(u);
    }
    for (int i = 0; i < int(queue.size()); ++i) {
        for (int v : g[queue[i]]) {
            if (seen_right[v]) continue;
            seen_right[v] = true;
            assert(mate[v] != -1);  // 最大マッチングなので増加路はない。
            seen_left[mate[v]] = true;
            queue.push_back(mate[v]);
        }
    }

    // 到達した左と未到達の右が最大独立集合。補集合は各マッチ辺から 1 端点ずつ取る最小頂点被覆。
    std::vector<int> left, right;
    for (int u = 0; u < n; ++u) {
        if (seen_left[u] != cover) left.push_back(u);
    }
    for (int v = 0; v < right_size; ++v) {
        if (seen_right[v] == cover) right.push_back(v);
    }
    return {std::move(left), std::move(right)};
}
} // namespace internal

inline std::pair<std::vector<int>, std::vector<int>> bipartite_independent_set(const std::vector<std::vector<int>>& g, int right_size) {
    return internal::bipartite_vertex_set(g, right_size, false);
}

inline std::pair<std::vector<int>, std::vector<int>> bipartite_vertex_cover(const std::vector<std::vector<int>>& g, int right_size) {
    return internal::bipartite_vertex_set(g, right_size, true);
}
