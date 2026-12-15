#include "graph/functional_graph.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    FunctionalGraph g(n);
    for (int v = 0; v < n; ++v) {
        int a;
        std::cin >> a;
        g.add_edge(v, a - 1);
    }
    g.build();

    // 始点自身も含め、閉路に入る前の頂点数と閉路の長さを足す。
    long ans = 0;
    for (int v = 0; v < n; ++v) {
        ans += g.dist_to_cycle[v] + g.cycle_length(v);
    }
    std::cout << ans << '\n';
}
