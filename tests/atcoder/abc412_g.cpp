#include "graph/general_weighted_matching.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> label;
    for (int v = 0; v < n; ++v) {
        int a;
        std::cin >> a;
        label.insert(label.end(), a, v);
    }
    std::vector<std::vector<bool>> adjacent(n, std::vector<bool>(n));
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        adjacent[u][v] = adjacent[v][u] = true;
    }

    // 頂点ごとに A_i 個の枠を作り、選ぶ辺の両端から 1 枠ずつ組にする。余りは同じ頂点内で 2 枠ずつ組む。
    // 同じ元の辺を 2 回使うより、両端でそれぞれ内部の組に直す方が得なので、最適解に重複はない。
    int s = int(label.size());
    int bonus = s / 2 + 1;  // 選べる辺数の上限 s/2 を超える加点で、まず組数を最大化する。
    std::vector<std::vector<std::pair<int, long>>> g(s);
    for (int i = 0; i < s; ++i) {
        for (int j = i + 1; j < s; ++j) {
            int u = label[i], v = label[j];
            if (u == v) g[i].emplace_back(j, bonus);
            else if (adjacent[u][v]) g[i].emplace_back(j, bonus - 1);
        }
    }
    auto [weight, pairs] = general_weighted_matching(g);
    std::cout << (2 * int(pairs.size()) == s ? s / 2 * bonus - int(weight) : -1) << '\n';
}
