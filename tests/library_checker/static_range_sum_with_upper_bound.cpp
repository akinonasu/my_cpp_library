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
        auto [count, sum] = wm.count_sum_less_eq(l, r, x);
        std::cout << count << ' ' << sum << '\n';
    }
}
