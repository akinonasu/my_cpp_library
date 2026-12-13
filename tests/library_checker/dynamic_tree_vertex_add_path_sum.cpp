#include <iostream>
#include <vector>
#include "graph/tree/link_cut_tree.hpp"

long op(long a, long b) { return a + b; }
long e() { return 0; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    LinkCutTree<long, op, e> tree(a);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        tree.link(u, v);
    }
    while (q--) {
        int t, u, v;
        std::cin >> t;
        if (t == 0) {
            int w, x;
            std::cin >> u >> v >> w >> x;
            tree.cut(u, v);
            tree.link(w, x);
        } else if (t == 1) {
            long x;
            std::cin >> u >> x;
            tree.set(u, tree.get(u) + x);
        } else {
            std::cin >> u >> v;
            std::cout << tree.prod(u, v) << '\n';
        }
    }
}
