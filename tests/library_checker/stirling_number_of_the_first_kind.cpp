#include "math/convolution/convolution.hpp"
#include "math/polynomial/taylor_shift.hpp"

#include <iostream>
#include <vector>

// 下降階乗 P_n(x) の係数が符号付き第 1 種スターリング数。
// P_{2m}(x) = P_m(x) P_m(x-m)。奇数なら最後に x-2m を掛ける。
std::vector<int> falling_factorial(int n) {
    if (n == 0) return {1};
    int m = n / 2;
    auto f = falling_factorial(m);
    auto g = convolution(f, taylor_shift(f, -m));
    if (n % 2 == 1) g = convolution(g, {-2 * m, 1});
    return g;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    auto s = falling_factorial(n);
    for (int k = 0; k <= n; ++k) std::cout << s[k] << (k == n ? '\n' : ' ');
}
