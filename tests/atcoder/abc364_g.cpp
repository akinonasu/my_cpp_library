#include "graph/steiner_tree_costs.hpp"

#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    while (m--) {
        int a, b;
        long c;
        std::cin >> a >> b >> c;
        --a;
        --b;
        g[a].emplace_back(b, c);
        g[b].emplace_back(a, c);
    }

    // 主要都市のうち先頭 K-1 個だけを固定し、最後の 1 都市の全候補を一度に求める。
    std::vector<int> terminals(k - 1);
    std::iota(terminals.begin(), terminals.end(), 0);
    auto costs = steiner_tree_costs(g, terminals);
    for (int v = k - 1; v < n; ++v) std::cout << costs[v] << '\n';
}
