#include "graph/graph_type.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    UndirectedGraphClassifier g(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        g.add_edge(a - 1, b - 1);
    }

    // 全頂点の次数が 2 でも、閉路が複数に分かれていたら No。
    std::cout << (g.is_cycle() ? "Yes" : "No") << '\n';
}
