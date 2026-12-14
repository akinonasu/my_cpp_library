#include "data_structure/wavelet_matrix.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    WaveletMatrix<int> wm(a);
    while (q--) {
        int l, r, x;
        std::cin >> l >> r >> x;
        // x は最大 10^9 なので、x 以下を x + 1 未満に読み替えられる。
        std::cout << wm.count_less(l, r, x + 1) << ' ' << wm.sum_less(l, r, x + 1) << '\n';
    }
}
