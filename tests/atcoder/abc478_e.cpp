#include "graph/scc.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    StronglyConnectedComponents g(n);
    std::vector<std::pair<int, int>> strict;
    for (int i = 0; i < q; ++i) {
        int t, u, v;
        std::cin >> t >> u >> v;
        --u;
        --v;
        g.add_edge(u, v);
        if (t == 1) strict.emplace_back(u, v);
    }

    // 互いに到達できる頂点は同じ値になるので、成分内に < があれば矛盾する。
    const auto& id = g.ids();
    for (auto [u, v] : strict) {
        if (id[u] == id[v]) {
            std::cout << "No\n";
            return 0;
        }
    }

    // 成分 ID はトポロジカル順なので、異なる成分を結ぶ辺では必ず値が増える。
    std::cout << "Yes\n";
    for (int i = 0; i < n; ++i) std::cout << id[i] + 1 << (i + 1 == n ? '\n' : ' ');
}
