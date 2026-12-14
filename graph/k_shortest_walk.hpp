#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

#include "dijkstra.hpp"

// 非負重みの有向グラフで s から t へのウォークの長さを昇順で最大 k 個返す。
// 頂点・辺の再訪を許し、平行辺や同じ長さのウォークも別々に数える。s == t なら長さ 0 の空のウォークを含む。
// 辺は {行き先, 重み}。k >= 0 で、返す長さがすべて long に収まること。足りない分は補わない。
// 時間 O((n+m) log(m+2) + k log(k+2))、追加空間 O(n+m+n log(m+2)+k)。
inline std::vector<long> k_shortest_walk(const std::vector<std::vector<std::pair<int, long>>>& g, int s, int t, int k) {
    using Wide = __int128_t;
    int n = int(g.size());
    assert(0 <= s && s < n && 0 <= t && t < n && k >= 0);
    if (k == 0) return {};

    Dijkstra<Wide> reverse(n);
    for (int u = 0; u < n; ++u) {
        for (int i = 0; i < int(g[u].size()); ++i) {
            auto [v, cost] = g[u][i];
            reverse.add_edge(v, u, cost, i);
        }
    }
    reverse.build(t);
    if (!reverse.reachable(s)) return {};

    auto narrow = [](Wide cost) {
        assert(cost <= std::numeric_limits<long>::max());
        return long(cost);
    };
    std::vector<long> ans{narrow(reverse.dist[s])};
    if (k == 1) return ans;

    // 木から外れる辺の追加コストは w + dist[v] - dist[u] (>= 0)。
    struct Detour {
        Wide delta;
        int to;
    };
    struct Node {
        int edge, left, right, rank;
    };
    std::vector<Detour> edges;
    std::vector<Node> nodes(1);
    auto delta = [&](int a) { return edges[nodes[a].edge].delta; };
    auto meld = [&](auto&& self, int a, int b, bool persistent) -> int {
        if (!a || !b) return a ? a : b;
        if (delta(a) > delta(b)) std::swap(a, b);
        Node node = nodes[a];
        node.right = self(self, node.right, b, persistent);
        if (nodes[node.left].rank < nodes[node.right].rank) std::swap(node.left, node.right);
        node.rank = nodes[node.right].rank + 1;
        if (!persistent) {
            nodes[a] = node;
            return a;
        }
        nodes.push_back(node);
        return int(nodes.size()) - 1;
    };

    // root[u] は u から t への最短路上の、すべての脱線辺を保持する永続左偏木。
    // 逆向き Dijkstra が選んだ親を使うので、重み 0 でも親をたどって閉路に入らない。
    std::vector<int> root(n, -1), path;
    for (int u = 0; u < n; ++u) {
        if (!reverse.reachable(u) || root[u] != -1) continue;
        for (int v = u; v != -1 && root[v] == -1; v = reverse.prev_vertex[v]) path.push_back(v);
        while (!path.empty()) {
            int v = path.back();
            path.pop_back();
            int local = 0;
            for (int i = 0; i < int(g[v].size()); ++i) {
                auto [to, cost] = g[v][i];
                if (i == reverse.prev_edge[v] || !reverse.reachable(to)) continue;
                edges.push_back({cost + reverse.dist[to] - reverse.dist[v], to});
                nodes.push_back({int(edges.size()) - 1, 0, 0, 1});
                local = meld(meld, local, int(nodes.size()) - 1, false);
            }
            int p = reverse.prev_vertex[v];
            root[v] = meld(meld, local, p == -1 ? 0 : root[p], true);
        }
    }

    using State = std::pair<Wide, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    if (root[s]) pq.emplace(reverse.dist[s] + delta(root[s]), root[s]);
    while (int(ans.size()) < k && !pq.empty()) {
        auto [cost, a] = pq.top();
        pq.pop();
        ans.push_back(narrow(cost));
        if (int(ans.size()) == k) break;

        auto [edge, left, right, rank] = nodes[a];
        // 最後の脱線を同じヒープ内で差し替えるか、その後ろに次の脱線を加える。
        if (left) pq.emplace(cost - edges[edge].delta + delta(left), left);
        if (right) pq.emplace(cost - edges[edge].delta + delta(right), right);
        int next = root[edges[edge].to];
        if (next) pq.emplace(cost + delta(next), next);
    }
    return ans;
}
