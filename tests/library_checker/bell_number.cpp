#include "math/combination.hpp"
#include "math/polynomial/formal_power_series.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    // ベル数の指数型母関数 exp(exp(x) - 1) の i 次係数に i! を掛ける。
    Combination<mint> comb(n + 1);
    std::vector<int> f(n + 1);
    for (int i = 1; i <= n; ++i) f[i] = comb.inv_fact(i).val();
    auto b = fps_exp(f, n + 1);
    for (int i = 0; i <= n; ++i) std::cout << comb.fact(i) * b[i] << (i == n ? '\n' : ' ');
}
