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
    for (int v = 1; v < n; ++v) {
        int p;
        std::cin >> p;
        hld.add_edge(p, v);
    }
    hld.build(0);

    // 重軽分解の順に並べると、部分木は根自身を含む連続区間になる。
    std::vector<long> values(n);
    for (int v = 0; v < n; ++v) values[hld.index(v)] = a[v];
    FenwickTree<long> ft(values);
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        if (type == 0) {
            long x;
            std::cin >> x;
            ft.add(hld.index(u), x);
        } else {
            auto [l, r] = hld.subtree_range(u);
            std::cout << ft.sum(l, r) << '\n';
        }
    }
}
