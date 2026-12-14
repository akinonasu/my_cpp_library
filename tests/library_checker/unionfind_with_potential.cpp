#include "data_structure/unionfind/unionfind.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    WeightedUnionFind<mint> uf(n);
    while (q--) {
        int t, u, v;
        std::cin >> t >> u >> v;
        // 求める差は a[u] - a[v] なので、merge と diff には v, u の順で渡す。
        if (t == 0) {
            mint x;
            std::cin >> x;
            std::cout << uf.merge(v, u, x) << '\n';
        } else if (uf.same(u, v)) {
            std::cout << uf.diff(v, u) << '\n';
        } else {
            std::cout << -1 << '\n';
        }
    }
}
