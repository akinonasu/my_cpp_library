#include "data_structure/segtree/applied_segtree.hpp"
#include "graph/heavy_light_decomposition.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    using Function = applied_seg::Affine<>::S;
    std::vector<Function> f(n);
    for (auto& [a, b] : f) std::cin >> a >> b;
    HeavyLightDecomposition hld(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        hld.add_edge(u, v);
    }
    hld.build();

    // 下りは重軽分解の順、上りは逆順。逆順での [l, r) の位置は [n-r, n-l)。
    std::vector<Function> values(n);
    for (int v = 0; v < n; ++v) values[hld.index(v)] = f[v];
    RangeAffine<> down(values);
    std::reverse(values.begin(), values.end());
    RangeAffine<> up(values);
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        if (type == 0) {
            long c, d;
            std::cin >> c >> d;
            int i = hld.index(u);
            down.set(i, {c, d});
            up.set(n - 1 - i, {c, d});
        } else {
            int v;
            long x;
            std::cin >> v >> x;
            hld.path_non_commutative_query(
                u, v, false,
                [&](int l, int r) { x = up.prod(n - r, n - l).eval(x); },
                [&](int l, int r) { x = down.prod(l, r).eval(x); });
            std::cout << x << '\n';
        }
    }
}
