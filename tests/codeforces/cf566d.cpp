#include "data_structure/unionfind/range_parallel_unionfind.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    RangeParallelUnionFind uf(n);
    while (q--) {
        int type, x, y;
        std::cin >> type >> x >> y;
        --x;
        --y;
        if (type == 1) {
            uf.merge(x, y, 1);
        } else if (type == 2) {
            // [x, y) と [x + 1, y + 1) を対応付け、隣り合う人を全員つなぐ。
            uf.merge(x, x + 1, y - x);
        } else {
            std::cout << (uf.same(x, y) ? "YES" : "NO") << '\n';
        }
    }
}
