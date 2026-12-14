#include "math/polynomial/formal_power_series.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    // オイラーの五角数定理で積 ∏(1 - x^i) を作る。その逆数の係数が分割数。
    std::vector<int> f(n + 1);
    f[0] = 1;
    for (int k = 1;; ++k) {
        int j = k * (3 * k - 1) / 2;
        if (j > n) break;
        f[j] = k % 2 == 0 ? 1 : -1;
        if (j + k <= n) f[j + k] = f[j];
    }
    auto p = fps_inv(f, n + 1);
    for (int i = 0; i <= n; ++i) std::cout << p[i] << (i == n ? '\n' : ' ');
}
