#pragma once

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace internal {

inline int tree_farthest_vertex(const std::vector<long>& dist) {
    return std::max_element(dist.begin(), dist.end()) - dist.begin();
}

inline std::pair<int, long> tree_diameter_edge(int to) { return {to, 1}; }
inline std::pair<int, long> tree_diameter_edge(std::pair<int, long> edge) { return edge; }

// 木の一意な経路に沿って距離を求める。経路復元に使うときだけ親も記録する。
template <class Graph>
std::vector<long> tree_distances_impl(const Graph& g, int s, std::vector<int>* parent = nullptr) {
    int n = int(g.size());
    assert(0 <= s && s < n);
    std::vector<long> dist(n, -1);
    if (parent) parent->assign(n, -1);
    std::vector<int> queue;
    queue.reserve(n);
    dist[s] = 0;
    queue.push_back(s);
    for (int head = 0; head < int(queue.size()); ++head) {
        int v = queue[head];
        for (const auto& edge : g[v]) {
            auto [to, cost] = tree_diameter_edge(edge);
            assert(0 <= to && to < n && cost >= 0);
            if (dist[to] != -1) continue;
            dist[to] = dist[v] + cost;
            if (parent) (*parent)[to] = v;
            queue.push_back(to);
        }
    }
    assert(int(queue.size()) == n);
    return dist;
}

}  // namespace internal

// 木の直径の結果
struct TreeDiameter {
    long length;
    int u;
    int v;
    std::vector<int> path;
};

namespace internal {

template <class Graph>
TreeDiameter tree_diameter_impl(const Graph& g) {
    int u = tree_farthest_vertex(tree_distances_impl(g, 0));
    std::vector<int> parent;
    auto du = tree_distances_impl(g, u, &parent);
    int v = tree_farthest_vertex(du);

    std::vector<int> path;
    for (int cur = v; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }
    std::reverse(path.begin(), path.end());
    return TreeDiameter{du[v], u, v, std::move(path)};
}

template <class Graph>
std::vector<long> tree_eccentricities_impl(const Graph& g) {
    int u = tree_farthest_vertex(tree_distances_impl(g, 0));
    auto du = tree_distances_impl(g, u);
    int v = tree_farthest_vertex(du);
    auto dv = tree_distances_impl(g, v);

    for (int i = 0; i < int(g.size()); ++i) {
        du[i] = std::max(du[i], dv[i]);
    }
    return du;
}

}  // namespace internal

// 頂点 s から各頂点への距離（重みなし木）
// 計算量: 時間 O(N), 空間 O(N)
// 事前条件: g は頂点数 N >= 1 の木, 0 <= s < N
inline std::vector<long> tree_distances(const std::vector<std::vector<int>>& g, int s) {
    return internal::tree_distances_impl(g, s);
}

// 頂点 s から各頂点への距離（重みあり木）
// 計算量: 時間 O(N), 空間 O(N)
// 事前条件: g は頂点数 N >= 1 の木（各辺の重みは非負）, 0 <= s < N
inline std::vector<long> tree_distances(const std::vector<std::vector<std::pair<int, long>>>& g, int s) {
    return internal::tree_distances_impl(g, s);
}

// 木の直径（長さ・両端点・単純パス）（重みなし木）
// 計算量: 時間 O(N), 空間 O(N)
// 事前条件: g は頂点数 N >= 1 の木
inline TreeDiameter tree_diameter(const std::vector<std::vector<int>>& g) {
    return internal::tree_diameter_impl(g);
}

// 木の直径（長さ・両端点・単純パス）（重みあり木）
// 計算量: 時間 O(N), 空間 O(N)
// 事前条件: g は頂点数 N >= 1 の木（各辺の重みは非負）
inline TreeDiameter tree_diameter(const std::vector<std::vector<std::pair<int, long>>>& g) {
    return internal::tree_diameter_impl(g);
}

// 木の中心（直径上の中心頂点：辺数が偶数なら 1 頂点、奇数なら 2 頂点）
// 計算量: 時間 O(N), 空間 O(N)
// 事前条件: g は頂点数 N >= 1 の木
inline std::vector<int> tree_centers(const std::vector<std::vector<int>>& g) {
    auto dia = tree_diameter(g);
    int k = int(dia.path.size());
    if (k % 2 == 1) return {dia.path[k / 2]};
    return {dia.path[k / 2 - 1], dia.path[k / 2]};
}

// 各頂点の偏心度（各頂点からの最遠頂点までの距離）（重みなし木）
// 計算量: 時間 O(N), 空間 O(N)
// 事前条件: g は頂点数 N >= 1 の木
inline std::vector<long> tree_eccentricities(const std::vector<std::vector<int>>& g) {
    return internal::tree_eccentricities_impl(g);
}

// 各頂点の偏心度（各頂点からの最遠頂点までの距離）（重みあり木）
// 計算量: 時間 O(N), 空間 O(N)
// 事前条件: g は頂点数 N >= 1 の木（各辺の重みは非負）
inline std::vector<long> tree_eccentricities(const std::vector<std::vector<std::pair<int, long>>>& g) {
    return internal::tree_eccentricities_impl(g);
}
