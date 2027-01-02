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
    WaveletMatrix<int> wm(a);
    long ans = 0;
    for (int j = 0; j < n; ++j) {
        // 右端の値より小さい左側の値だけが寄与する。
        auto [count, sum] = wm.count_sum_less(0, j, a[j]);
        ans += long(a[j]) * count - sum;
    }
    std::cout << ans << '\n';
}
