#include "graph/tree_path_affine_sum.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<mint> a(n);
    for (auto& x : a) std::cin >> x;
    std::vector<TreePathAffineSum<mint>::Edge> edges(n - 1);
    for (auto& [u, v, b, c] : edges) std::cin >> u >> v >> b >> c;

    TreePathAffineSum<mint> tree(a, edges);
    while (q--) {
        int t, i, root;
        mint x, y;
        std::cin >> t >> i >> x;
        if (t == 0) {
            tree.set_vertex(i, x);
        } else {
            std::cin >> y;
            tree.set_edge(i, x, y);
        }
        std::cin >> root;
        std::cout << tree.sum(root) << '\n';
    }
}
