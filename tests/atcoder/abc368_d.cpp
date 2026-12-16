#include "graph/virtual_tree.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        std::cin >> a >> b;
        g[a - 1].push_back(b - 1);
        g[b - 1].push_back(a - 1);
    }
    std::vector<int> vertices(k);
    for (int& v : vertices) {
        std::cin >> v;
        --v;
    }

    // 補助木の辺の長さは、圧縮する前の辺数。木の頂点数は辺数より 1 多い。
    auto tree = virtual_tree(g, vertices);
    std::cout << std::accumulate(tree.length.begin(), tree.length.end(), 1) << '\n';
}
