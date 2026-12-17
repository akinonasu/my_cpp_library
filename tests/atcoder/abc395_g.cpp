#include "graph/steiner_tree_costs.hpp"

#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int u = 0; u < n; ++u) {
        for (int v = 0; v < n; ++v) {
            long c;
            std::cin >> c;
            if (u != v) g[u].emplace_back(v, c);
        }
    }

    // 先頭 K 頂点に s も加えて固定すると、全ての t の答えが一度に求まる。
    std::vector<int> terminals(k + 1);
    std::iota(terminals.begin(), terminals.end(), 0);
    std::vector<std::vector<long>> costs(n);
    int q;
    std::cin >> q;
    while (q--) {
        int s, t;
        std::cin >> s >> t;
        --s;
        --t;
        if (costs[s].empty()) {
            terminals.back() = s;
            costs[s] = steiner_tree_costs(g, terminals);
        }
        std::cout << costs[s][t] << '\n';
    }
}
