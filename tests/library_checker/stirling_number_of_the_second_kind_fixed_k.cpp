#include "math/combination.hpp"
#include "math/polynomial/formal_power_series.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    // 第2種スターリング数 S(i, k) は (exp(x) - 1)^k / k! の i 次係数を i! 倍したもの。
    Combination<mint> comb(n + 1);
    std::vector<int> f(n + 1);
    for (int i = 1; i <= n; ++i) f[i] = comb.inv_fact(i).val();
    auto g = fps_pow(f, k, n + 1);
    mint inv = comb.inv_fact(k);
    for (int i = k; i <= n; ++i) std::cout << comb.fact(i) * inv * g[i] << (i == n ? '\n' : ' ');
}
