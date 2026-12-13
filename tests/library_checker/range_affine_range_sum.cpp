#include "data_structure/lazy_segtree/lazy_segtree.hpp"
#include "math/modular/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<mint> a(n);
    for (auto& x : a) std::cin >> x;
    RangeAffineSum<mint> seg(a);
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 0) {
            mint b, c;
            std::cin >> b >> c;
            seg.apply(l, r, {b, c});
        } else {
            std::cout << seg.prod(l, r).sum << '\n';
        }
    }
}
