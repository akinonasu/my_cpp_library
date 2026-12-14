#include "math/convolution/subset_convolution.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int bits;
    std::cin >> bits;
    int n = 1 << bits;
    std::vector<mint> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    // 各集合を、共通部分のない 2 集合に分ける全通りの積を足す。
    auto c = subset_convolution(a, b);
    for (int i = 0; i < n; ++i) std::cout << c[i] << (i + 1 == n ? '\n' : ' ');
}
