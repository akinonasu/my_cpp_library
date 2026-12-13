#include "graph/flow/max_flow.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int l, r, m;
    std::cin >> l >> r >> m;
    std::vector<std::vector<int>> g(l + r);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(l + v);
        g[l + v].push_back(u);
    }

    // 孤立点を省き、近い頂点がメモリ上でも近くなるよう BFS 順に番号を振る。
    std::vector<int> id(l + r, -1), order;
    for (int u = 0; u < l; ++u) {
        if (id[u] != -1 || g[u].empty()) continue;
        id[u] = int(order.size());
        order.push_back(u);
        for (int i = id[u]; i < int(order.size()); ++i) {
            for (int v : g[order[i]]) {
                if (id[v] != -1) continue;
                id[v] = int(order.size());
                order.push_back(v);
            }
        }
    }

    // s → 左 → 右 → t の各辺の容量を 1 とし、流れた左右間の辺を復元する。
    int s = int(order.size()), t = s + 1;
    MaxFlow mf(t + 1);
    for (int u : order) {
        if (u < l) {
            mf.add_edge(s, id[u], 1);
            for (int v : g[u]) mf.add_edge(id[u], id[v], 1);
        } else {
            mf.add_edge(id[u], t, 1);
        }
    }
    std::cout << mf.flow(s, t) << '\n';
    for (auto e : mf.edges()) {
        if (e.from == s || e.to == t || !e.flow) continue;
        std::cout << order[e.from] << ' ' << order[e.to] - l << '\n';
    }
}
