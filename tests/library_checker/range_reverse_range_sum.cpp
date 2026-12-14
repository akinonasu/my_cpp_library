#include "data_structure/lazy_reversible_treap.hpp"

#include <iostream>
#include <vector>

// 和は反転しても変わらず、値の更新はないので作用は恒等写像だけ。
long op(long x, long y) { return x + y; }
long e() { return 0; }
struct Identity {};
long mapping(Identity, long sum, int) { return sum; }
Identity composition(Identity, Identity) { return {}; }
Identity id() { return {}; }
using Sequence = LazyReversibleTreap<long, op, e, Identity, mapping, composition, id, true>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    Sequence seq(a);
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        if (type == 0) {
            seq.reverse(l, r);
        } else {
            std::cout << seq.prod(l, r) << '\n';
        }
    }
}
