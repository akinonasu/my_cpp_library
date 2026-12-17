#include "math/convolution/cyclic_correlation.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n), b(n);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;

    // OR の各ビットは、両方が 0 の位置だけ 0 になる。その個数は最大 N なので法を超えない。
    std::vector<int> sum(n), zero_a(n), zero_b(n);
    for (int bit = 1; bit <= 16; bit *= 2) {
        for (int i = 0; i < n; ++i) {
            zero_a[i] = (a[i] & bit) == 0;
            zero_b[i] = (b[i] & bit) == 0;
        }
        auto both_zero = cyclic_correlation(zero_a, zero_b);
        for (int s = 0; s < n; ++s) sum[s] += bit * (n - both_zero[s]);
    }
    std::cout << *std::max_element(sum.begin(), sum.end()) << '\n';
}
