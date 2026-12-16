#include "data_structure/wavelet_matrix.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 頻度だけを使うため、重みの累積和は持たない。
    WaveletMatrix<int, void> wm(a);
    int q;
    std::cin >> q;
    while (q--) {
        int l, r, x;
        std::cin >> l >> r >> x;
        std::cout << wm.rank(x, l - 1, r) << '\n';
    }
}
