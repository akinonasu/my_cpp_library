#include "data_structure/wavelet_matrix.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    // 出現回数だけを求めるので、重みの累積和は持たない。
    WaveletMatrix<int, void> wm(a);
    while (q--) {
        int l, r, x;
        std::cin >> l >> r >> x;
        std::cout << wm.rank(x, l, r) << '\n';
    }
}
