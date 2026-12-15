#include "graph/euler_tour_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    EulerTourTree tree(a);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        tree.link(u, v);
    }
    while (q--) {
        int t, v, p;
        std::cin >> t >> v >> p;
        if (t == 0) {
            int w, x;
            std::cin >> w >> x;
            tree.cut(v, p);
            tree.link(w, x);
        } else if (t == 1) {
            long delta;
            std::cin >> delta;
            tree.subtree_add(v, p, delta);
        } else {
            std::cout << long(tree.subtree_sum(v, p)) << '\n';
        }
    }
}
