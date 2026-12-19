#include <iostream>

#include "graph/dijkstra.hpp"
#include "graph/range_edge_graph.hpp"

// Codeforces 786B: https://codeforces.com/problemset/problem/786/B
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q, start;
    if (!(std::cin >> n >> q >> start)) return 0;

    RangeEdgeGraph route(n);
    for (int i = 0; i < q; ++i) {
        int type, v;
        std::cin >> type >> v;
        --v;
        if (type == 1) {
            int u;
            long w;
            std::cin >> u >> w;
            route.add_edge(v, u - 1, w);
        } else {
            int l, r;
            long w;
            std::cin >> l >> r >> w;
            // 入力の 1 始まり・閉区間 [l, r] を、0 始まりの [l-1, r) に。
            if (type == 2) route.add_point_to_range(v, l - 1, r, w);
            else route.add_range_to_point(l - 1, r, v, w);
        }
    }

    // 補助頂点も経由して最短路を求め、元の頂点だけを出力する。
    auto dist = dijkstra(route.graph(), start - 1);
    for (int v = 0; v < n; ++v) std::cout << dist[v] << (v + 1 == n ? '\n' : ' ');
}
