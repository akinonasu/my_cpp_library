#include "data_structure/unionfind/unionfind.hpp"
#include "graph/eulerian_trail.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u;
        --v;
    }
    int k;
    std::cin >> k;
    std::vector<char> required(m);
    for (int i = 0; i < k; ++i) {
        int x;
        std::cin >> x;
        required[x - 1] = true;
    }

    // 何度でも通れる辺でつながる頂点を縮約し、指定辺だけを 1 回ずつ通る。
    UnionFind uf(n);
    for (int i = 0; i < m; ++i) {
        if (!required[i]) uf.merge(edges[i].first, edges[i].second);
    }
    // 縮約で生じた自己ループや多重辺も、指定辺ごとに 1 本ずつ残す。
    std::vector<std::pair<int, int>> contracted;
    contracted.reserve(k);
    for (int i = 0; i < m; ++i) {
        if (!required[i]) continue;
        auto [u, v] = edges[i];
        contracted.emplace_back(uf.leader(u), uf.leader(v));
    }
    std::cout << (eulerian_trail(n, contracted).ok ? "Yes" : "No") << '\n';
}
