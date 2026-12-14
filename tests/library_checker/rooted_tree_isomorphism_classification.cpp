#include "graph/tree_isomorphism.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    for (int v = 1; v < n; ++v) {
        int p;
        std::cin >> p;
        g[p].push_back(v);
        g[v].push_back(p);
    }

    auto id = subtree_ids(g, 0);
    // 同型な部分木の ID は共通で、0 始まりの連番になる。
    std::cout << *std::max_element(id.begin(), id.end()) + 1 << '\n';
    for (int v = 0; v < n; ++v) std::cout << id[v] << (v + 1 == n ? '\n' : ' ');
}
