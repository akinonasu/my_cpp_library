#pragma once
#include <algorithm>
#include <cassert>
#include <deque>
#include <initializer_list>
#include <utility>
#include <vector>

namespace internal {

inline std::pair<int, long> bfs_edge(int v) { return {v, 1}; }
inline std::pair<int, long> bfs_edge(std::pair<int, long> e) { return e; }

template <class Edge>
std::vector<int> bfs_impl(const std::vector<std::vector<Edge>>& g, const std::vector<int>& starts, int goal) {
    int n = int(g.size());
    std::vector<int> dist(n, -1), parent;
    if (goal != -1) parent.assign(n, -1);
    std::deque<int> q;
    for (int s : starts) {
        assert(0 <= s && s < n);
        if (dist[s] == 0) continue;
        dist[s] = 0;
        q.push_back(s);
    }

    std::vector<char> done(n);
    while (!q.empty()) {
        int v = q.front();
        q.pop_front();
        if (done[v]) continue;
        done[v] = true;
        if (v == goal) break;
        for (const auto& e : g[v]) {
            auto [u, cost] = bfs_edge(e);
            assert(0 <= u && u < n && (cost == 0 || cost == 1));
            int d = dist[v] + int(cost);
            if (dist[u] != -1 && dist[u] <= d) continue;
            dist[u] = d;
            if (goal != -1) parent[u] = v;
            if (cost == 0) q.push_front(u);
            else q.push_back(u);
        }
    }

    if (goal == -1) return dist;
    if (dist[goal] == -1) return {};
    std::vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    return path;
}

}  // namespace internal

// 重みなしグラフで最も近い始点からの距離を返す。始点なし・到達不能は -1。
// 頂点は [0, n)。各関数は時間 O(n+m+始点数)、追加空間 O(n)。
inline std::vector<int> bfs(const std::vector<std::vector<int>>& g, const std::vector<int>& starts) {
    return internal::bfs_impl(g, starts, -1);
}

inline std::vector<int> bfs(const std::vector<std::vector<int>>& g, int start) {
    return bfs(g, std::vector<int>{start});
}

inline std::vector<int> bfs(const std::vector<std::vector<int>>& g, std::initializer_list<int> starts) {
    return bfs(g, std::vector<int>(starts));
}

// start から goal への最短経路の頂点列を 1 つ返す。到達不能は空、同じ頂点なら 1 要素。
inline std::vector<int> bfs_path(const std::vector<std::vector<int>>& g, int start, int goal) {
    assert(0 <= goal && goal < int(g.size()));
    return internal::bfs_impl(g, {start}, goal);
}

// 辺は {行き先, 重み}、重みは 0 または 1。戻り値と計算量は bfs, bfs_path と同じ。
inline std::vector<int> zero_one_bfs(const std::vector<std::vector<std::pair<int, long>>>& g,
                                     const std::vector<int>& starts) {
    return internal::bfs_impl(g, starts, -1);
}

inline std::vector<int> zero_one_bfs(const std::vector<std::vector<std::pair<int, long>>>& g, int start) {
    return zero_one_bfs(g, std::vector<int>{start});
}

inline std::vector<int> zero_one_bfs(const std::vector<std::vector<std::pair<int, long>>>& g,
                                     std::initializer_list<int> starts) {
    return zero_one_bfs(g, std::vector<int>(starts));
}

inline std::vector<int> zero_one_bfs_path(const std::vector<std::vector<std::pair<int, long>>>& g, int start, int goal) {
    assert(0 <= goal && goal < int(g.size()));
    return internal::bfs_impl(g, {start}, goal);
}
