#include "graph/chordal_graph_recognition.hpp"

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
    auto [ok, vertices] = chordal_graph_recognition(g);
    int k = int(vertices.size());
    if (ok) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n"
                  << k << '\n';
    }
    for (int i = 0; i < k; ++i) std::cout << vertices[i] << (i + 1 == k ? '\n' : ' ');
}
