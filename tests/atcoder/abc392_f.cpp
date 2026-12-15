#include "data_structure/fenwick_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> p(n), ans(n);
    for (int& x : p) std::cin >> x;

    // 大きい数から位置を確定する。空きマスを 1 として、左から p[i] 番目の空きを探す。
    FenwickTree<int> free_slots(std::vector<int>(n, 1));
    for (int i = n - 1; i >= 0; --i) {
        int pos = free_slots.lower_bound(p[i]);
        ans[pos] = i + 1;
        free_slots.add(pos, -1);
    }
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << ans[i];
    }
    std::cout << '\n';
}
