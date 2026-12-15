#include "graph/dijkstra.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;

    Dijkstra<long> d(n);
    while (m--) {
        int u, v;
        long b;
        std::cin >> u >> v >> b;
        --u;
        --v;
        // 到着先の頂点コストを辺に足すので、同じ無向辺でも向きによって重みが異なる。
        d.add_edge(u, v, b + a[v]);
        d.add_edge(v, u, b + a[u]);
    }
    d.build(0);

    // 始点のコストだけは移動時に払っていない。
    for (int v = 1; v < n; ++v) {
        if (v > 1) std::cout << ' ';
        std::cout << a[0] + d[v];
    }
    std::cout << '\n';
}
