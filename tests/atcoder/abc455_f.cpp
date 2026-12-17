#include "data_structure/segtree/inner_product.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    // 同じ列を 2 本持ち、両方を同時に更新すると、内積が二乗和になる。
    std::vector<mint> a(n);
    RangeInnerProduct<mint> seg(a, a);
    const mint half = mint(2).inv();
    while (q--) {
        int l, r;
        mint x;
        std::cin >> l >> r >> x;
        --l;
        seg.apply_add_both(l, r, x, x);
        // 各組の積は初めて同じスライムになる瞬間に 1 回だけ現れる。
        mint sum = seg.prod_sum_a(l, r);
        mint squares = seg.prod_inner_product(l, r);
        std::cout << (sum * sum - squares) * half << '\n';
    }
}
