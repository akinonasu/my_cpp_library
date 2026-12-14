#include "data_structure/fenwick_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;
    // 初期配列からまとめて O(n) で構築する。
    FenwickTree<long> ft(a);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << ft.sum(l, r) << '\n';
    }
}
