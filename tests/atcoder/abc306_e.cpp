#include "data_structure/k_smallest_sum.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k, q;
    std::cin >> n >> k >> q;
    std::vector<int> a(n);
    KLargestSum top(k);
    for (int x : a) top.insert(x);

    while (q--) {
        int x, y;
        std::cin >> x >> y;
        --x;
        // 同じ点数が複数あっても、更新前の点数を 1 個だけ消して入れ直す。
        top.erase(a[x]);
        a[x] = y;
        top.insert(y);
        std::cout << top.sum() << '\n';
    }
}
