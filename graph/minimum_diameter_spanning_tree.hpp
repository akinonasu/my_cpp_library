#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <tuple>
#include <vector>
#include "dijkstra.hpp"

// 非負重みの無向辺 {u, v, cost} を 1 本ずつ与え、全域木の直径の最小値と元の辺番号を返す。
// 多重辺・自己ループ可。0〜1 頂点なら {0, {}}、非連結なら {-1, {}}。最小直径は long に収まること。
// 頂点数 n、辺数 m として時間 O(n(n+m) log(n+m+2))、追加空間 O(n^2+m)。
struct MinimumDiameterSpanningTree {
    long diameter;
    std::vector<int> edge_ids;
};

inline MinimumDiameterSpanningTree minimum_diameter_spanning_tree(int n, const std::vector<std::tuple<int, int, long>>& edges) {
    assert(0 <= n && n < std::numeric_limits<int>::max());
    if (n <= 1) return {0, {}};

    // 木の直径の中点は全頂点を直径の半分以内に収める。逆に任意の中心からの最短路木は
    // 最大距離の 2 倍以下の直径を持つ。半整数の中心も扱えるよう、以下の距離はすべて 2 倍。
    // 最短距離は最小直径以下なので、2 倍しても unsigned long の最大値（未到達）未満。
    using Distance = unsigned long;
    Dijkstra<Distance> g(n + 1);
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [u, v, w] = edges[i];
        assert(0 <= u && u < n && 0 <= v && v < n && w >= 0);
        g.add_undirected_edge(u, v, Distance(2) * w, i);
    }
    std::vector<std::vector<Distance>> d(n);
    for (int u = 0; u < n; ++u) {
        g.build(u);
        if (!g.reachable(0)) return {-1, {}};
        d[u] = g.dist;
    }

    Distance best = g.inf, left = 0, right = 0;
    int s = -1, t = -1, center_edge = -1;
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    for (int u = 0; u < n; ++u) {
        std::sort(order.begin(), order.end(), [&](int x, int y) { return d[u][x] < d[u][y]; });
        if (d[u][order.back()] < best) {
            best = d[u][order.back()];
            s = u;
            left = 0;
            center_edge = -1;
        }
        for (auto [v, w, id] : g.g[u]) {
            // より短い別経路があれば、その上の点で代用できる。
            if (u >= v || w == 0 || w != d[u][v]) continue;
            // u 経由で届く頂点は距離順の先頭にまとめられる。前半・後半の最遠距離を a, b とし、
            // 辺上で max(a+x, b+w-x) を最小化。交点が辺の外なら頂点中心で十分。
            Distance b = 0;
            for (int i = n - 1; i > 0; --i) {
                b = std::max(b, d[v][order[i]]);
                Distance a = d[u][order[i - 1]];
                __int128_t x = (__int128_t(b) + w - a) / 2;
                if (0 < x && x < w && a + x < best) {
                    best = a + x;
                    s = u;
                    t = v;
                    left = x;
                    right = w - x;
                    center_edge = id;
                }
            }
        }
    }

    // 仮想頂点 n から中心の両端（頂点中心ならその 1 点）へ接続し、復元時に元の辺へ戻す。
    assert(best <= std::numeric_limits<long>::max());
    MinimumDiameterSpanningTree result{long(best), {}};
    g.add_edge(n, s, left);
    if (center_edge != -1) {
        g.add_edge(n, t, right);
        result.edge_ids.push_back(center_edge);
    }
    g.build(n);
    for (int i = 0; i < n; ++i) {
        if (g.prev_edge[i] != -1) result.edge_ids.push_back(g.prev_edge[i]);
    }
    return result;
}
