#include "data_structure/segtree/segtree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // -1 は未定（単位元）、正数は確定した色、0 は複数の色が混在する状態。
    auto op = [](int x, int y) {
        if (x == -1) return y;
        if (y == -1) return x;
        return x == y ? x : 0;
    };
    auto e = [] { return -1; };
    SegTree<int, op, e> colors(a);
    while (q--) {
        int type, x, y;
        std::cin >> type >> x >> y;
        if (type == 1) {
            colors.set(x - 1, y);
        } else {
            std::cout << (colors.prod(x - 1, y) != 0 ? "Yes" : "No") << '\n';
        }
    }
}
