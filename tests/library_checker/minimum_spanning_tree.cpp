#include "graph/minimum_spanning_tree.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    std::vector<std::vector<int>> ids(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long w;
        std::cin >> u >> v >> w;
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
        ids[u].push_back(i);
        ids[v].push_back(i);
    }

    auto mst = minimum_spanning_forest(g);
    std::cout << mst.cost << '\n';
    // Prim 法で新たに木に加わる v 側から元の辺番号を探す。各 v は一度だけなので合計 O(m)。
    for (int i = 0; i < int(mst.edges.size()); ++i) {
        auto [u, v, w] = mst.edges[i];
        auto it = std::find(g[v].begin(), g[v].end(), std::pair{u, w});
        if (i) std::cout << ' ';
        std::cout << ids[v][it - g[v].begin()];
    }
    std::cout << '\n';
}
