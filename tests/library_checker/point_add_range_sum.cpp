#include "data_structure/fenwick_tree/fenwick_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;
    FenwickTree<long> ft(a);
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int p;
            long x;
            std::cin >> p >> x;
            ft.add(p, x);
        } else {
            int l, r;
            std::cin >> l >> r;
            std::cout << ft.sum(l, r) << '\n';
        }
    }
}
