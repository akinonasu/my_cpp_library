#include "math/combination.hpp"
#include "math/polynomial/formal_power_series.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    // (exp(x) - 1) / x の逆数の i 次係数は B_i / i!。この定義では B_1 = -1/2。
    Combination<mint> comb(n + 2);
    std::vector<int> f(n + 1);
    for (int i = 0; i <= n; ++i) f[i] = comb.inv_fact(i + 1).val();
    auto b = fps_inv(f, n + 1);
    for (int i = 0; i <= n; ++i) std::cout << comb.fact(i) * b[i] << (i == n ? '\n' : ' ');
}
