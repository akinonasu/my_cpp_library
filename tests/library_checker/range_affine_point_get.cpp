#include "data_structure/segtree/applied_segtree.hpp"
#include "data_structure/segtree/dual_segtree.hpp"

#include <iostream>
#include <vector>

using F = applied_seg::Affine<int>;
int mapping(F::S f, int x) { return f.eval(x); }
// 双対セグ木は新しい作用を先に受け取る。古い g の後に f を適用する。
F::S composition(F::S f, F::S g) { return F::op(g, f); }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    DualSegTree<int, F::S, mapping, composition, F::e> seg(a);
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 0) {
            int l, r, b, c;
            std::cin >> l >> r >> b >> c;
            seg.apply(l, r, {b, c});
        } else {
            int i;
            std::cin >> i;
            std::cout << seg.get(i) << '\n';
        }
    }
}
