#include "graph/functional_graph.hpp"
#include "utility/input.hpp"

#include <iostream>

int main() {
    int n = read_val<int>();
    FunctionalGraph g(read_vec<int>(n, true));

    // 始点自身も含め、閉路に入る前の頂点数と閉路の長さを足す。
    long ans = 0;
    for (int v = 0; v < n; ++v) {
        ans += g.dist_to_cycle[v] + g.cycle_length(v);
    }
    std::cout << ans << '\n';
}
