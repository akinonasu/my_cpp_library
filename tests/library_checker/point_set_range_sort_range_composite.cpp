#include "data_structure/segtree/applied_segtree.hpp"
#include "data_structure/segtree/sortable_segtree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    using F = applied_seg::Affine<int>;
    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<int, F::S>> a(n);
    for (auto& [key, f] : a) std::cin >> key >> f.a >> f.b;
    SortableSegTree<F::S, F::op, F::e> seg(a);
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int i, key;
            F::S f;
            std::cin >> i >> key >> f.a >> f.b;
            seg.set(i, key, f);
        } else {
            int l, r;
            std::cin >> l >> r;
            if (t == 1) {
                int x;
                std::cin >> x;
                std::cout << seg.prod(l, r).eval(x) << '\n';
            } else {
                seg.sort(l, r, t == 3);
            }
        }
    }
}
