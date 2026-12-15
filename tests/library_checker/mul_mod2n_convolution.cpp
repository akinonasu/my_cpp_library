#include "math/convolution/mul_mod2n_convolution.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int bits;
    std::cin >> bits;
    int n = 1 << bits;
    std::vector<int> a(n), b(n);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;
    auto c = mul_mod2n_convolution(a, b);
    for (int i = 0; i < n; ++i) std::cout << c[i] << (i + 1 == n ? '\n' : ' ');
}
