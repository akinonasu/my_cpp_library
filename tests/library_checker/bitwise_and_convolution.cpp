#include "math/convolution/bitwise_convolution.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int bits;
    std::cin >> bits;
    // 入力の先頭は配列長ではなくビット数。0 ビットなら長さ 1。
    int n = 1 << bits;
    std::vector<mint> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    auto c = and_convolution(a, b);
    for (int i = 0; i < n; ++i) std::cout << c[i] << (i + 1 == n ? '\n' : ' ');
}
