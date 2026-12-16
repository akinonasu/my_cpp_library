#include "graph/minimum_spanning_tree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int i = 0; i < m; ++i) {
        int k, first;
        long cost;
        std::cin >> k >> cost >> first;
        --first;
        // 重みの小さい順に辺を加えるとき、各クリークは同じ重みの星形でも同じ成分を結ぶ。
        for (int j = 1; j < k; ++j) {
            int v;
            std::cin >> v;
            --v;
            g[first].emplace_back(v, cost);
            g[v].emplace_back(first, cost);
        }
    }

    auto [connected, weight] = minimum_spanning_tree(g);
    std::cout << (connected ? weight : -1) << '\n';
}
