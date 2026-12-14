#include "graph/cycle_detection.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    CycleDetector g(n, true);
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
    // 有向版では辺番号だけを閉路の順に 1 行ずつ出力する。
    std::cout << cycle.edges.size() << '\n';
    for (int id : cycle.edges) std::cout << id << '\n';
}
