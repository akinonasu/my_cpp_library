#include "graph/heavy_light_decomposition.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    HeavyLightDecomposition hld(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v;
        hld.add_edge(u, v);
    }
    hld.build();
    while (q--) {
        int s, t, k;
        std::cin >> s >> t >> k;
        // 始点を 0 番目とし、終点を越えるなら -1。
        std::cout << hld.jump(s, t, k) << '\n';
    }
}
