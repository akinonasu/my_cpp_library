#include <iostream>
#include <numeric>
#include <vector>

#include "graph/max_flow.hpp"

// Codeforces 546E: https://codeforces.com/problemset/problem/546/E
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long> a(n), b(n);
    for (long& x : a) std::cin >> x;
    for (long& x : b) std::cin >> x;

    // 各都市を出発側と到着側に分け、移動できる組だけを辺で結ぶ。
    int s = 2 * n, t = s + 1;
    MaxFlow flow(t + 1);
    std::vector<std::vector<int>> edge_id(n, std::vector<int>(n, -1));
    auto allow = [&](int from, int to) {
        edge_id[from][to] = flow.add_edge(from, n + to, a[from]);
    };
    for (int i = 0; i < n; ++i) {
        flow.add_edge(s, i, a[i]);
        flow.add_edge(n + i, t, b[i]);
        allow(i, i);
    }
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        allow(u - 1, v - 1);
        allow(v - 1, u - 1);
    }

    long total = std::accumulate(a.begin(), a.end(), 0L);
    if (total != std::accumulate(b.begin(), b.end(), 0L) || flow.flow(s, t, total) != total) {
        std::cout << "NO\n";
        return 0;
    }

    // 実際に辺を流れた量が、各都市間の移動人数になる。
    std::cout << "YES\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int id = edge_id[i][j];
            std::cout << (id == -1 ? 0 : flow.get_edge(id).flow) << (j + 1 == n ? '\n' : ' ');
        }
    }
}
