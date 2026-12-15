#include "graph/st_numbering.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int cases;
    std::cin >> cases;
    while (cases--) {
        int n, m, s, t;
        std::cin >> n >> m >> s >> t;
        std::vector<std::vector<int>> g(n);
        while (m--) {
            int u, v;
            std::cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        auto [ok, p] = st_numbering(g, s, t);
        if (!ok) {
            std::cout << "No\n";
            continue;
        }
        std::cout << "Yes\n";
        for (int v = 0; v < n; ++v) std::cout << p[v] << (v + 1 == n ? '\n' : ' ');
    }
}
