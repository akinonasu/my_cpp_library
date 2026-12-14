#include "graph/lowlink.hpp"

#include <algorithm>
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

    // 橋を除いた後の成分番号ごとに頂点をまとめる。
    auto id = lowlink(g).component;
    int k = *std::max_element(id.begin(), id.end()) + 1;
    std::vector<std::vector<int>> groups(k);
    for (int v = 0; v < n; ++v) groups[id[v]].push_back(v);
    std::cout << k << '\n';
    for (const auto& group : groups) {
        std::cout << group.size();
        for (int v : group) std::cout << ' ' << v;
        std::cout << '\n';
    }
}
