#include "graph/cycle_detection.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    CycleDetector g(n, false);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        g.add_edge(u, v);
    }
    auto cycle = g.find_cycle();
    if (!cycle.ok) {
        std::cout << -1 << '\n';
        return 0;
    }
    // 末尾に始点を重ねず、自己ループや平行辺でも入力の辺番号を保つ。
    int k = int(cycle.edges.size());
    std::cout << k << '\n';
    for (int i = 0; i < k; ++i) std::cout << cycle.vertices[i] << (i + 1 == k ? '\n' : ' ');
    for (int i = 0; i < k; ++i) std::cout << cycle.edges[i] << (i + 1 == k ? '\n' : ' ');
}
