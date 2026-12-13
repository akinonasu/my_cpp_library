#include <iostream>
#include <utility>
#include <vector>
#include "graph/tree/link_cut_tree.hpp"

using Affine = std::pair<long, long>;
constexpr long mod = 998244353;
Affine op(Affine f, Affine g) { return {g.first * f.first % mod, (g.first * f.second + g.second) % mod}; }
Affine e() { return {1, 0}; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<Affine> f(n);
    for (auto& [a, b] : f) std::cin >> a >> b;
    LinkCutTree<Affine, op, e> tree(f);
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
            long c, d;
            std::cin >> u >> c >> d;
            tree.set(u, {c, d});
        } else {
            long x;
            std::cin >> u >> v >> x;
            auto [a, b] = tree.prod(u, v);
            std::cout << (a * x + b) % mod << '\n';
        }
    }
}
