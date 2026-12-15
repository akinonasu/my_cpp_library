#include "data_structure/segtree/inner_product.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<mint> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;

    // A に x を足すと内積は x × B の区間和だけ増える。B の更新も同様。
    RangeInnerProduct<mint> seg(a, b);
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        --l;  // 1 始まりの閉区間から 0 始まりの [l, r) に直す。
        if (type == 3) {
            std::cout << seg.prod_inner_product(l, r) << '\n';
        } else {
            mint x;
            std::cin >> x;
            if (type == 1) {
                seg.apply_add_a(l, r, x);
            } else {
                seg.apply_add_b(l, r, x);
            }
        }
    }
}
