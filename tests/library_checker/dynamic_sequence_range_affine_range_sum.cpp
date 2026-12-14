#include "data_structure/lazy_reversible_treap.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

struct Affine {
    mint a, b;
};
mint op(mint x, mint y) { return x + y; }
mint e() { return 0; }
// 区間長は木から受け取る。既存の作用 g の後に新しい作用 f を適用する。
mint mapping(Affine f, mint sum, int len) { return f.a * sum + f.b * len; }
Affine composition(Affine f, Affine g) { return {f.a * g.a, f.a * g.b + f.b}; }
Affine id() { return {1, 0}; }
using Sequence = LazyReversibleTreap<mint, op, e, Affine, mapping, composition, id, true>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<mint> a(n);
    for (auto& x : a) std::cin >> x;
    Sequence seq;
    seq.reserve(n + q);
    seq.assign(a);
    while (q--) {
        int type, l;
        std::cin >> type >> l;
        if (type == 0) {
            mint x;
            std::cin >> x;
            seq.insert(l, x);
        } else if (type == 1) {
            seq.erase(l);
        } else {
            int r;
            std::cin >> r;
            if (type == 2) {
                seq.reverse(l, r);
            } else if (type == 3) {
                mint b, c;
                std::cin >> b >> c;
                seq.apply(l, r, {b, c});
            } else {
                std::cout << seq.prod(l, r) << '\n';
            }
        }
    }
}
