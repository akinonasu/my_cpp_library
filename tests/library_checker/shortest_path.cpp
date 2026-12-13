#include "graph/shortest_path/dijkstra.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s, t;
    std::cin >> n >> m >> s >> t;
    Dijkstra<long> g(n);
    while (m--) {
        int a, b;
        long c;
        std::cin >> a >> b >> c;
        g.add_edge(a, b, c);
    }
    g.build(s);
    auto path = g.restore_path(t);
    if (path.empty()) {
        std::cout << -1 << '\n';
        return 0;
    }
    int k = int(path.size()) - 1;
    std::cout << g[t] << ' ' << k << '\n';
    for (int i = 0; i < k; ++i) std::cout << path[i] << ' ' << path[i + 1] << '\n';
}
