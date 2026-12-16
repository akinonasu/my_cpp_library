#include "graph/different_color_dijkstra.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, k, l;
    std::cin >> n >> m >> k >> l;
    std::vector<int> country(n), popular(l);
    for (int& x : country) std::cin >> x;
    for (int& v : popular) {
        std::cin >> v;
        --v;
    }

    std::vector<std::vector<std::pair<int, long>>> g(n);
    while (m--) {
        int u, v;
        long c;
        std::cin >> u >> v >> c;
        --u;
        --v;
        g[u].emplace_back(v, c);
        g[v].emplace_back(u, c);
    }

    // 人気者を始点、国を色とすれば、各人と国の異なる人気者までの最小コストが得られる。
    auto dist = different_color_dijkstra(g, popular, country);
    for (int v = 0; v < n; ++v) {
        if (v) std::cout << ' ';
        std::cout << dist[v];
    }
    std::cout << '\n';
}
