#include "math/combination.hpp"
#include "math/polynomial/formal_power_series.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    // 符号付き第 1 種の指数型母関数は log(1+x)^k / k!。先頭の x^k を除いて計算する。
    Combination<mint> comb(n + 2);
    std::vector<int> f(n - k + 1);
    for (int i = 0; i <= n - k; ++i) f[i] = (i % 2 ? -1 : 1) * int(comb.inv(i + 1).val());
    auto g = fps_pow(f, k, n - k + 1);
    auto scale = comb.inv_fact(k);
    for (int i = k; i <= n; ++i) std::cout << comb.fact(i) * scale * g[i - k] << (i == n ? '\n' : ' ');
}
