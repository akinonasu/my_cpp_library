#include "data_structure/segtree/segtree.hpp"
#include "graph/heavy_light_decomposition.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    HeavyLightDecomposition hld(n);
    struct Edge {
        int u, v;
        long w;
    };
    std::vector<Edge> edges(n - 1);
    for (auto& [u, v, w] : edges) {
        std::cin >> u >> v >> w;
        hld.add_edge(--u, --v);
    }
    hld.build();

    // 各辺の重みを子側の頂点に載せ、入力順の辺番号から更新位置を引けるようにする。
    std::vector<int> pos(n - 1);
    std::vector<long> a(n);
    for (int i = 0; i < n - 1; ++i) {
        auto [u, v, w] = edges[i];
        pos[i] = hld.index(hld.edge_to_child(u, v));
        a[pos[i]] = w;
    }
    RangeSum<long> seg(a);

    int q;
    std::cin >> q;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int i;
            long w;
            std::cin >> i >> w;
            seg.set(pos[i - 1], w);
        } else {
            int u, v;
            std::cin >> u >> v;
            long dist = 0;
            // 辺の和なので LCA 自身は除く。同じ頂点なら区間がなく、答えは 0。
            hld.path_query(u - 1, v - 1, true, [&](int l, int r) {
                dist += seg.prod(l, r);
            });
            std::cout << dist << '\n';
        }
    }
}
