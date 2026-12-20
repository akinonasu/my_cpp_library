#include "graph/topological_sort.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    DirectedGraph g(n);
    for (int i = 0; i < m; ++i) {
        int k;
        std::cin >> k;
        int prev = -1;
        for (int j = 0; j < k; ++j) {
            int color;
            std::cin >> color;
            --color;
            // 上の色を先に取り除く。隣同士だけに順序を課せば十分。
            if (prev != -1) g.add_edge(prev, color);
            prev = color;
        }
    }

    std::cout << (topological_sort(g.adj()).first ? "Yes" : "No") << '\n';
}
