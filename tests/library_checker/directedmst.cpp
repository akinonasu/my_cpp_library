#include <iostream>
#include <utility>
#include <vector>
#include "graph/directed_mst.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, root;
    std::cin >> n >> m >> root;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long w;
        std::cin >> u >> v >> w;
        g[u].emplace_back(v, w);
    }
    auto ans = directed_mst(g, root);
    std::cout << long(ans.cost) << '\n';
    for (int i = 0; i < n; ++i) std::cout << ans.parent[i] << (i + 1 == n ? '\n' : ' ');
}
