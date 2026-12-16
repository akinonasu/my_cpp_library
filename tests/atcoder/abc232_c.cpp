#include "graph/graph_isomorphism.hpp"

#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    auto read_graph = [&] {
        std::vector<std::vector<int>> g(n);
        for (int i = 0; i < m; ++i) {
            int a, b;
            std::cin >> a >> b;
            g[a - 1].push_back(b - 1);
            g[b - 1].push_back(a - 1);
        }
        return g;
    };

    // 頂点の番号を付け替えて、ひもの接続関係を一致させられるかだけを使う。
    auto g = read_graph();
    auto h = read_graph();
    std::cout << (graph_isomorphism(g, h).first ? "Yes" : "No") << '\n';
}
