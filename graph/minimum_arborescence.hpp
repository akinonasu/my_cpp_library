#pragma once
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

// root から全頂点へ到達できる有向全域木の {成否, 最小コスト}（Chu–Liu/Edmonds 法）。
// 空グラフまたは到達不能なら {false, 0}。空でなければ 0 <= root < n。
// g[u] に {行き先, 重み} を入れる。負辺・多重辺・自己ループも可。
// 時間 O(n(m+1))、追加空間 O(n+m)。縮約時の差と総和は 128 bit で扱う。
inline std::pair<bool, __int128_t> minimum_arborescence(
    const std::vector<std::vector<std::pair<int, long>>>& g, int root) {
    int n = int(g.size());
    if (n == 0) return {false, 0};
    assert(0 <= root && root < n);
    struct Edge {
        int from, to;
        __int128_t cost;
    };
    std::vector<Edge> edges;
    for (int u = 0; u < n; ++u) {
        for (auto [v, w] : g[u]) {
            assert(0 <= v && v < n);
            if (u != v && v != root) edges.push_back({u, v, w});
        }
    }

    __int128_t total = 0;
    while (true) {
        // 根以外の各頂点には、まず最安の入辺を選ぶ。
        std::vector<int> parent(n, -1);
        std::vector<__int128_t> cost(n);
        for (auto [u, v, w] : edges) {
            if (parent[v] == -1 || w < cost[v]) {
                parent[v] = u;
                cost[v] = w;
            }
        }
        for (int v = 0; v < n; ++v) {
            if (v != root && parent[v] == -1) return {false, 0};
            total += cost[v];
        }

        // 親をたどり、今回の探索で再訪した頂点から閉路を 1 つにまとめる。
        std::vector<int> seen(n, -1), id(n, -1);
        int cnt = 0;
        for (int s = 0; s < n; ++s) {
            if (seen[s] != -1) continue;
            int v = s;
            while (v != root && seen[v] == -1) {
                seen[v] = s;
                v = parent[v];
            }
            if (v == root || seen[v] != s) continue;
            int u = v;
            do {
                id[u] = cnt;
                u = parent[u];
            } while (u != v);
            ++cnt;
        }
        if (cnt == 0) return {true, total};
        for (int& x : id) if (x == -1) x = cnt++;

        // u -> v を採用すると、先に足した v の入辺を置き換える。
        std::vector<Edge> next;
        next.reserve(edges.size());
        for (auto [u, v, w] : edges) {
            if (id[u] != id[v]) next.push_back({id[u], id[v], w - cost[v]});
        }
        edges.swap(next);
        root = id[root];
        n = cnt;
    }
}
