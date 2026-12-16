#include "data_structure/segtree/sparse_segtree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<long> x(n);
    for (long& p : x) std::cin >> p;

    // 座標を圧縮せず、村のある位置だけに人口を設定する。他の位置は単位元の 0。
    auto add = [](long a, long b) { return a + b; };
    auto zero = [] { return 0L; };
    SparseSegTree<long, add, zero> population;
    for (long p : x) {
        long people;
        std::cin >> people;
        population.set(p, people);
    }

    int q;
    std::cin >> q;
    while (q--) {
        long l, r;
        std::cin >> l >> r;
        std::cout << population.prod(l, r + 1) << '\n';
    }
}
