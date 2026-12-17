#include "data_structure/segtree/segtree.hpp"
#include "geometry/manhattan_bounds.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<monoid::ManhattanBounds> points(n);
    for (auto& p : points) {
        long x, y;
        std::cin >> x >> y;
        p = {x, y};
    }

    // x+y, x-y の両端を 1 本のセグ木にまとめ、点を置き換えても区間の最遠距離を求められるようにする。
    MonoidSegTree<monoid::ManhattanBounds> seg(points);
    while (q--) {
        int type;
        long x, y;
        std::cin >> type;
        if (type == 1) {
            int i;
            std::cin >> i >> x >> y;
            seg.set(i - 1, {x, y});
        } else {
            int l, r;
            std::cin >> l >> r >> x >> y;
            std::cout << seg.prod(l - 1, r).farthest(x, y) << '\n';
        }
    }
}
