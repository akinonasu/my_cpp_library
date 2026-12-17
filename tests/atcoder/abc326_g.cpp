#include "graph/maximum_weight_closure.hpp"

#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    // 実績は 0..m-1。スキルごとに、レベル 2, 3, 4, 5 への強化をそれぞれ 1 頂点にする。
    auto id = [m](int i, int level) { return m + 4 * i + level - 2; };
    std::vector<std::vector<int>> g(m + 4 * n);
    std::vector<long> weight(m + 4 * n);
    for (int i = 0; i < n; ++i) {
        long cost;
        std::cin >> cost;
        for (int level = 2; level <= 5; ++level) {
            int v = id(i, level);
            weight[v] = -cost;
            if (level > 2) g[v].push_back(v - 1);
        }
    }
    for (int j = 0; j < m; ++j) std::cin >> weight[j];

    // 実績を選ぶなら対応する強化が必要。同じ強化を複数の実績で共有しても費用は 1 回だけ。
    for (int j = 0; j < m; ++j) {
        for (int i = 0; i < n; ++i) {
            int level;
            std::cin >> level;
            if (level >= 2) g[j].push_back(id(i, level));
        }
    }
    std::cout << maximum_weight_closure(g, weight).first << '\n';
}
