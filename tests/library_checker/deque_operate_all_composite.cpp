#include "data_structure/segtree/applied_segtree.hpp"
#include "data_structure/sequence/swag.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    using F = applied_seg::Affine<>;
    AggregateDeque<F::S, F::op, F::e> dq;
    int q;
    std::cin >> q;
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0 || t == 1) {
            long a, b;
            std::cin >> a >> b;
            if (t == 0)
                dq.push_front({a, b});
            else
                dq.push_back({a, b});
        } else if (t == 2) {
            dq.pop_front();
        } else if (t == 3) {
            dq.pop_back();
        } else {
            long x;
            std::cin >> x;
            std::cout << dq.prod().eval(x) << '\n';
        }
    }
}
