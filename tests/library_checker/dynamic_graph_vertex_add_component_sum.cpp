#include <iostream>
#include <vector>
#include "graph/connectivity/offline_dynamic_component_sum.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    OfflineDynamicComponentSum g(a);
    while (q--) {
        int t, u;
        std::cin >> t >> u;
        if (t <= 1) {
            int v;
            std::cin >> v;
            if (t == 0)
                g.add_edge(u, v);
            else
                g.remove_edge(u, v);
        } else if (t == 2) {
            long x;
            std::cin >> x;
            g.add_weight(u, x);
        } else {
            g.query_sum(u);
        }
    }
    for (auto x : g.solve()) std::cout << long(x) << '\n';
}
