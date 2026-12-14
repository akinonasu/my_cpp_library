#include "graph/heavy_light_decomposition.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    HeavyLightDecomposition hld(n);
    // 根は頂点 0 で、親が与えられるのは頂点 1 以降。
    for (int v = 1; v < n; ++v) {
        int p;
        std::cin >> p;
        hld.add_edge(p, v);
    }
    hld.build(0);
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        std::cout << hld.lca(u, v) << '\n';
    }
}
