#include "data_structure/segtree/lazy_segtree.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<mint> a(n);
    for (auto& x : a) std::cin >> x;

    RangeAffineSum<mint> seg(a);
    while (m--) {
        int l, r;
        mint x;
        std::cin >> l >> r >> x;
        --l;
        // 各要素が書き換わる確率が p なら、期待値 E は (1-p)E + pX に変わる。
        mint p = mint(r - l).inv();
        seg.apply(l, r, {1 - p, p * x});
    }
    for (int i = 0; i < n; ++i) {
        if (i) std::cout << ' ';
        std::cout << seg.get(i).sum;
    }
    std::cout << '\n';
}
