#include "graph/offline_dynamic_component_sum.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    OfflineDynamicComponentSum g(a);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        g.add_edge(u, v);
    }
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int u, v, w, x;
            std::cin >> u >> v >> w >> x;
            g.remove_edge(u, v);
            g.add_edge(w, x);
        } else if (t == 1) {
            int p;
            long x;
            std::cin >> p >> x;
            g.add_weight(p, x);
        } else {
            // 親との辺を一時的に切ると、v 側の連結成分がちょうど求める部分木。
            int v, p;
            std::cin >> v >> p;
            g.remove_edge(v, p);
            g.query_sum(v);
            g.add_edge(v, p);
        }
    }
    for (auto x : g.solve()) std::cout << long(x) << '\n';
}
