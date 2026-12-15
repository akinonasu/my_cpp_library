#include "data_structure/fenwick_tree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    FenwickTree<long> bit(a);
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int x;
            std::cin >> x;
            --x;
            std::swap(a[x], a[x + 1]);
            bit.set(x, a[x]);
            bit.set(x + 1, a[x + 1]);
        } else {
            int l, r;
            std::cin >> l >> r;
            // 1 始まりの閉区間 [l, r] は 0 始まりの半開区間 [l - 1, r)。
            std::cout << bit.sum(l - 1, r) << '\n';
        }
    }
}
