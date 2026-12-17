#include "graph/tree_diameter.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<long>> d(n, std::vector<long>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            std::cin >> d[i][j];
            d[j][i] = d[i][j];
        }
    }

    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int v = 1; v < n; ++v) {
        // 根 0 から v への経路上にある頂点のうち、v 自身を除いて最も深いものが親。
        int p = 0;
        for (int u = 1; u < n; ++u) {
            if (u != v && d[0][u] + d[u][v] == d[0][v] && d[0][u] > d[0][p]) p = u;
        }
        g[p].emplace_back(v, d[p][v]);
        g[v].emplace_back(p, d[p][v]);
    }

    // 重みは正なので親へ進むたびに根からの距離は減り、候補は必ず木になる。
    for (int s = 0; s < n; ++s) {
        if (tree_distances(g, s) != d[s]) {
            std::cout << "No\n";
            return 0;
        }
    }
    std::cout << "Yes\n";
}
