#include "data_structure/unionfind/unionfind.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> g(n);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    // 最小次数の頂点 s と元のグラフで隣り合わない頂点は、補グラフで全て同じ成分。
    int s = 0;
    for (int i = 1; i < n; ++i)
        if (g[i].size() < g[s].size()) s = i;
    UnionFind uf(n);
    std::vector<int> mark(n, -1);
    auto merge_non_neighbors = [&](int u) {
        for (int v : g[u]) mark[v] = u;
        for (int v = 0; v < n; ++v)
            if (mark[v] != u && v != u) uf.merge(u, v);
    };
    merge_non_neighbors(s);
    // あとは s の隣接点を端点に持つ辺だけ調べる。n * deg(s) <= 2m なので全体で O((n+m) α(n))。
    for (int u : g[s]) merge_non_neighbors(u);

    std::cout << uf.count() << '\n';
    for (const auto& group : uf.groups()) {
        std::cout << group.size();
        for (int v : group) std::cout << ' ' << v;
        std::cout << '\n';
    }
}
