#include "data_structure/fenwick_tree.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    // 配列の添字ではなく値ごとに、出現個数と総和を持つ。
    constexpr int limit = 500000;
    FenwickTree<> counts(limit + 1), sums(limit + 1);
    auto add = [&](int value, int delta) {
        counts.add(value, delta);
        sums.add(value, long(value) * delta);
    };
    for (int& v : a) {
        std::cin >> v;
        add(v, 1);
    }

    while (q--) {
        int type, x, y;
        std::cin >> type >> x >> y;
        if (type == 1) {
            --x;
            add(a[x], -1);
            a[x] = y;
            add(a[x], 1);
        } else {
            // x > y なら全項が x。上限を x に直せば同じ式で扱える。
            int l = x, r = std::max(x, y);
            std::cout << l * counts.sum(l) + sums.sum(l, r + 1) + r * (n - counts.sum(r + 1)) << '\n';
        }
    }
}
