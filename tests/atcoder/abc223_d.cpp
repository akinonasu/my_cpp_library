#include "graph/topological_sort.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        g[a - 1].push_back(b - 1);
    }

    // 第 2 引数を true にすると、次に置ける頂点のうち最小のものを選ぶ。
    auto [ok, order] = topological_sort(g, true);
    if (!ok) {
        std::cout << -1 << '\n';
        return 0;
    }
    for (int i = 0; i < n; ++i) {
        if (i) std::cout << ' ';
        std::cout << order[i] + 1;
    }
    std::cout << '\n';
}
