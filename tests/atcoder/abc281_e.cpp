#include "data_structure/k_smallest_sum.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, k;
    std::cin >> n >> m >> k;

    KSmallestSum<> window(k);
    std::vector<int> ring(m);
    for (int i = 0; i < n; ++i) {
        // m 個前の値を 1 個だけ削除する。同じ値が窓に複数あってもよい。
        int& x = ring[i % m];
        if (i >= m) window.erase(x);
        std::cin >> x;
        window.insert(x);
        if (i + 1 >= m) std::cout << window.sum() << (i + 1 == n ? '\n' : ' ');
    }
}
