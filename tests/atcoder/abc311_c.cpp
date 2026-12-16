#include "graph/cycle_detection.hpp"

#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    CycleDetector g(n);
    for (int i = 0; i < n; ++i) {
        int a;
        std::cin >> a;
        g.add_edge(i, a - 1);
    }

    // 各頂点から必ず次へ進めるので閉路がある。始点は任意なので最小の頂点を先頭にする。
    auto cycle = g.find_cycle().vertices;
    std::rotate(cycle.begin(), std::min_element(cycle.begin(), cycle.end()), cycle.end());
    int m = int(cycle.size());
    std::cout << m << '\n';
    for (int i = 0; i < m; ++i) {
        if (i) std::cout << ' ';
        std::cout << cycle[i] + 1;
    }
    std::cout << '\n';
}
