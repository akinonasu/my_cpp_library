#include "data_structure/segtree/applied_segtree.hpp"
#include "data_structure/swag.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 前から取り出す順に写像を作用させる。
    using F = applied_seg::Affine<>;
    AggregateDeque<F::S, F::op, F::e> queue;
    int q;
    std::cin >> q;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 0) {
            long a, b;
            std::cin >> a >> b;
            queue.push_back({a, b});
        } else if (type == 1) {
            queue.pop_front();
        } else {
            long x;
            std::cin >> x;
            std::cout << queue.prod().eval(x) << '\n';
        }
    }
}
