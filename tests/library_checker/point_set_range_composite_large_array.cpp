#include "data_structure/segtree/applied_segtree.hpp"
#include "data_structure/segtree/sparse_segtree.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    // 未更新の点は恒等写像なので、更新した点だけを添字順に合成すればよい。
    using F = applied_seg::Affine<int>;
    SparseSegTree<F::S, F::op, F::e> seg(0, n);
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int p, c, d;
            std::cin >> p >> c >> d;
            seg.set(p, {c, d});
        } else {
            int l, r, x;
            std::cin >> l >> r >> x;
            std::cout << seg.prod(l, r).eval(x) << '\n';
        }
    }
}
