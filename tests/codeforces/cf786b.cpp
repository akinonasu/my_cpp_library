#include <iostream>
#include <limits>
#include <set>
#include <utility>
#include <vector>

#include "graph/range_edge_graph.hpp"

// Codeforces 786B: https://codeforces.com/problemset/problem/786/B
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q, start;
    if (!(std::cin >> n >> q >> start)) return 0;

    RangeEdgeGraph route(n);
    for (int i = 0; i < q; ++i) {
        int type, v;
        std::cin >> type >> v;
        --v;
        if (type == 1) {
            int u;
            long w;
            std::cin >> u >> w;
            route.add_edge(v, u - 1, w);
        } else {
            int l, r;
            long w;
            std::cin >> l >> r >> w;
            // 入力の 1 始まり・閉区間 [l, r] を、0 始まりの [l-1, r) に。
            if (type == 2) route.add_point_to_range(v, l - 1, r, w);
            else route.add_range_to_point(l - 1, r, v, w);
        }
    }

    // 辺をコピーせず、距離更新時は古い候補を消してキューを頂点数以下に抑える。
    const auto& g = route.graph();
    const long inf = std::numeric_limits<long>::max();
    std::vector<long> dist(g.size(), inf);
    std::set<std::pair<long, int>> pending;
    dist[start - 1] = 0;
    pending.emplace(0, start - 1);
    while (!pending.empty()) {
        auto [cost, v] = *pending.begin();
        pending.erase(pending.begin());
        for (auto [u, w] : g[v]) {
            long next = cost + w;
            if (next >= dist[u]) continue;
            if (dist[u] != inf) pending.erase({dist[u], u});
            dist[u] = next;
            pending.emplace(next, u);
        }
    }

    // 補助頂点の距離は出力しない。
    for (int v = 0; v < n; ++v) std::cout << (dist[v] == inf ? -1 : dist[v]) << (v + 1 == n ? '\n' : ' ');
}
