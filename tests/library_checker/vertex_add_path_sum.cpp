#include "data_structure/fenwick_tree.hpp"
#include "graph/heavy_light_decomposition.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;
    HeavyLightDecomposition hld(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        hld.add_edge(u, v);
    }
    hld.build();

    // 各頂点の値を部分木全体に加算する。差分の累積和が根からのパス和になる。
    std::vector<long> diff(n + 1);
    for (int v = 0; v < n; ++v) {
        auto [l, r] = hld.subtree_range(v);
        diff[l] += a[v];
        diff[r] -= a[v];
    }
    FenwickTree<long> ft(diff);
    auto root_sum = [&](int v) { return ft.sum(hld.index(v) + 1); };
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        if (type == 0) {
            long x;
            std::cin >> x;
            auto [l, r] = hld.subtree_range(u);
            ft.add(l, x);
            ft.add(r, -x);
            a[u] += x;
        } else {
            int v;
            std::cin >> v;
            int w = hld.lca(u, v);
            std::cout << root_sum(u) + root_sum(v) - 2 * root_sum(w) + a[w] << '\n';
        }
    }
}
