#include "data_structure/segtree/applied_segtree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<applied_seg::Affine<>::S> f(n);
    for (auto& [a, b] : f) std::cin >> a >> b;
    RangeAffine<> seg(f);
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int p;
            long c, d;
            std::cin >> p >> c >> d;
            seg.set(p, {c, d});
        } else {
            int l, r;
            long x;
            std::cin >> l >> r >> x;
            std::cout << seg.prod(l, r).eval(x) << '\n';
        }
    }
}
