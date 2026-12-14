#pragma once
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

// 重み付き DAG で s から各頂点への最長路。辺は {to, cost}、負の重み・平行辺も可。
// 頂点数・各入次数は int に収まること。空グラフは s = 0 とする。
// 到達不能な頂点の dist は 0、parent は -1。s 自身の parent も -1。
// 閉路が 1 つでもあれば acyclic = false で各配列は空。時間 O(n+m)、追加空間 O(n)。
struct DagLongestPaths {
    bool acyclic;
    std::vector<char> reachable;
    std::vector<__int128_t> dist;
    std::vector<int> parent;
};

inline DagLongestPaths dag_longest_paths(const std::vector<std::vector<std::pair<int, long>>>& g, int s) {
    int n = int(g.size());
    assert(n == 0 ? s == 0 : 0 <= s && s < n);
    if (n == 0) return {true, {}, {}, {}};
    std::vector<int> deg(n), order;
    order.reserve(n);
    for (const auto& es : g)
        for (auto [to, cost] : es) {
            assert(0 <= to && to < n);
            ++deg[to];
        }
    for (int v = 0; v < n; ++v)
        if (deg[v] == 0) order.push_back(v);

    DagLongestPaths res{true, std::vector<char>(n), std::vector<__int128_t>(n), std::vector<int>(n, -1)};
    res.reachable[s] = true;
    for (int i = 0; i < int(order.size()); ++i) {
        int v = order[i];
        for (auto [to, cost] : g[v]) {
            if (res.reachable[v]) {
                __int128_t nd = res.dist[v] + cost;
                if (!res.reachable[to] || res.dist[to] < nd) {
                    res.reachable[to] = true;
                    res.dist[to] = nd;
                    res.parent[to] = v;
                }
            }
            if (--deg[to] == 0) order.push_back(to);
        }
    }
    if (int(order.size()) != n) return {false, {}, {}, {}};
    return res;
}
