#include "graph/parent_tree.hpp"
#include "graph/tree_dp.hpp"
#include "utility/input.hpp"

#include <iostream>

int main() {
    int n = read_val<int>();
    auto g = read_graph(n, n - 1);
    Tree tree(tree_order(g).second);
    auto [length, a, b] = tree.diameter();

    int q = read_val<int>();
    while (q--) {
        int u = read_zero_idx<int>();
        int k = read_val<int>();
        // 直径の両端の少なくとも一方は u から最遠。片方へ k 歩進めなければもう片方を試す。
        int v = tree.jump(u, a, k);
        if (v == -1) v = tree.jump(u, b, k);
        std::cout << (v == -1 ? -1 : v + 1) << '\n';
    }
}
