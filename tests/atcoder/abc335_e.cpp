#include "data_structure/unionfind/unionfind.hpp"
#include "graph/dag_longest_paths.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::vector<std::pair<int, int>> edges(m);
    UnionFind uf(n);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u;
        --v;
        if (a[u] == a[v]) uf.merge(u, v);
    }

    // 同値の隣接頂点を縮約し、値が増える向きだけに辺を張ると DAG になる。
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (auto [u, v] : edges) {
        if (a[u] == a[v]) continue;
        if (a[u] > a[v]) std::swap(u, v);
        g[uf.leader(u)].emplace_back(uf.leader(v), 1);
    }

    // 通過辺数 + 1 が値の種類数。到達不能なら 0。
    auto res = dag_longest_paths(g, uf.leader(0));
    int t = uf.leader(n - 1);
    std::cout << (res.reachable[t] ? int(res.dist[t]) + 1 : 0) << '\n';
}
