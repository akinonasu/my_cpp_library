#include "math/convolution/divisor_convolution.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    // 問題の添字 i を配列の i - 1 に置き、最小公倍数が n 以下の組だけを集計する。
    std::vector<mint> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    auto c = lcm_convolution(a, b);
    for (int i = 0; i < n; ++i) std::cout << c[i] << (i + 1 == n ? '\n' : ' ');
}
