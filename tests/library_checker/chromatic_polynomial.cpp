#include "graph/chromatic_polynomial.hpp"
#include "math/modint.hpp"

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
    }
    auto p = chromatic_polynomial<mint>(g);
    for (int i = 0; i <= n; ++i) std::cout << p[i] << (i == n ? '\n' : ' ');
}
