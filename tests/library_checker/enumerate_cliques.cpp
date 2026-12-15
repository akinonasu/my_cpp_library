#include "graph/enumerate_cliques.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<mint> x(n);
    for (auto& v : x) std::cin >> v;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    mint ans = 0;
    enumerate_cliques(g, [&](const std::vector<int>& clique) {
        mint product = 1;
        for (int v : clique) product *= x[v];
        ans += product;
    });
    std::cout << ans << '\n';
}
