#include <iostream>
#include <vector>
#include "graph/tree/tree_distance_range.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    std::vector<std::vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    TreeDistanceRangeAdd<long> tree(g, a);
    while (q--) {
        int t, p;
        std::cin >> t >> p;
        if (t == 0) {
            int l, r;
            long x;
            std::cin >> l >> r >> x;
            tree.add(p, l, r, x);
        } else {
            std::cout << tree.get(p) << '\n';
        }
    }
}
