#include "graph/complement_graph_bfs.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> removed(n);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        removed[u].push_back(v);
        removed[v].push_back(u);
    }

    auto bfs = complement_graph_bfs(removed, 0);
    if (bfs.dist[n - 1] == -1) {
        std::cout << -1 << '\n';
        return 0;
    }

    using Mint = StaticModInt<998244353>;
    std::vector<Mint> ways(n), total(n);
    ways[0] = total[0] = 1;
    for (int v : bfs.order) {
        int d = bfs.dist[v];
        if (d == 0) continue;
        // 直前の層の合計から、削除された辺を通る分だけを引く。
        ways[v] = total[d - 1];
        for (int u : removed[v]) {
            if (bfs.dist[u] == d - 1) ways[v] -= ways[u];
        }
        total[d] += ways[v];
    }
    std::cout << ways[n - 1] << '\n';
}
