#include "graph/dynamic_star_min_cut.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long w;
        std::cin >> u >> v >> w;
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    DynamicStarMinCut cut(g, a);
    while (q--) {
        int v;
        long w;
        std::cin >> v >> w;
        cut.set(v, w);
        std::cout << cut.min_cut() << '\n';
    }
}
