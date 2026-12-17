#include "graph/cycle_detection.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        CycleDetector g(n, false);
        while (m--) {
            int a, b;
            std::cin >> a >> b;
            g.add_edge(a - 1, b - 1);
        }

        // 無向グラフの奇閉路を O(N + M) で復元する。始点は末尾に重ねない。
        auto cycle = g.find_odd_cycle();
        if (!cycle.ok) {
            std::cout << -1 << '\n';
            continue;
        }
        int k = int(cycle.vertices.size());
        std::cout << k << '\n';
        for (int i = 0; i < k; ++i) std::cout << cycle.vertices[i] + 1 << (i + 1 == k ? '\n' : ' ');
    }
}
