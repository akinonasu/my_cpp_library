#include "data_structure/unionfind/unionfind.hpp"

#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::tuple<long, int, int>> edges(n - 1);
    for (auto& [w, u, v] : edges) {
        std::cin >> u >> v >> w;
        --u;
        --v;
    }
    std::sort(edges.begin(), edges.end());

    // 軽い辺から結ぶと、初めてつながる頂点対の経路上の最大重みは w。
    // 併合前の 2 成分から 1 頂点ずつ選ぶので、対の数はサイズの積になる。
    UnionFind uf(n);
    long ans = 0;
    for (auto [w, u, v] : edges) {
        ans += w * uf.size(u) * uf.size(v);
        uf.merge(u, v);
    }
    std::cout << ans << '\n';
}
