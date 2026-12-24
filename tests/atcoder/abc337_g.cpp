#include "data_structure/wavelet_matrix.hpp"
#include "graph/heavy_light_decomposition.hpp"
#include "utility/input.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    int n = read_val<int>();
    auto tree = HeavyLightDecomposition::from_graph(read_graph(n, n - 1));

    // 部分木を連続区間にし、その中で指定した頂点番号より小さい頂点を数える。
    std::vector<int> order(n);
    for (int v = 0; v < n; ++v) order[tree.index(v)] = v;
    WaveletMatrix<int, void> wm(order);

    // 根が 0 のときの転倒数に、根を各辺に沿って移したときの差分を重ねる。時間 O(N log N)。
    std::vector<long> diff(n + 1);
    for (int v = 1; v < n; ++v) {
        auto [l, r] = tree.subtree_range(v);
        int inside = wm.count_less(l, r, v);
        diff[0] += inside;

        // 親 p から v に移すと、v は部分木の外の自分未満を得て、p は内側の自分未満を失う。
        int delta = (v - inside) - wm.count_less(l, r, tree.parent(v));
        diff[l] += delta;
        diff[r] -= delta;
    }
    std::partial_sum(diff.begin(), diff.end(), diff.begin());
    for (int v = 0; v < n; ++v) std::cout << diff[tree.index(v)] << (v + 1 == n ? '\n' : ' ');
}
