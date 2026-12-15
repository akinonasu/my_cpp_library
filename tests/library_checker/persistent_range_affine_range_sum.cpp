#include "data_structure/segtree/persistent_lazy_segtree.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<mint> a(n);
    for (auto& x : a) std::cin >> x;
    PersistentLazySegTree<RangeAffineSum<mint>> seg(a);
    seg.reserve_updates(q);

    // 問題の版 k は version[k + 1]。初期版は -1 で、総和の問い合わせは版を作らない。
    std::vector<int> version(q + 1);
    for (int i = 0; i < q; ++i) {
        int t, k, l, r;
        std::cin >> t >> k;
        int v = version[k + 1];
        if (t == 0) {
            mint b, c;
            std::cin >> l >> r >> b >> c;
            version[i + 1] = seg.apply(v, l, r, {b, c});
        } else if (t == 1) {
            int s;
            std::cin >> s >> l >> r;
            version[i + 1] = seg.copy_range(v, version[s + 1], l, r);
        } else {
            std::cin >> l >> r;
            std::cout << seg.prod(v, l, r).sum << '\n';
        }
    }
}
