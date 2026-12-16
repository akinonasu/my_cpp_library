#include "graph/dijkstra.hpp"
#include "graph/range_edge_graph.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    RangeEdgeGraph g(n);
    for (int i = 0; i < m; ++i) {
        int l, r;
        long cost;
        std::cin >> l >> r >> cost;
        --l;
        // 区間内の全組に両方向の辺ができる。自己辺もできるが正の重みなので最短距離に影響しない。
        g.add_range_to_range(l, r, l, r, cost);
    }
    std::cout << dijkstra(g.graph(), 0)[n - 1] << '\n';
}
