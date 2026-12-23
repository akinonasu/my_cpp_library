#include "math/combination.hpp"
#include "math/modint.hpp"
#include "math/polynomial/polynomial_product.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<mint>> factors(m);
    for (auto& f : factors) {
        int c;
        std::cin >> c;
        f.resize(c + 1);
        f[0] = 1;
        f[c] = -1;
    }
    // Π(1-x^c) の s 次係数は、合計 s 枚のラベル集合について (-1)^集合サイズ を足したもの。
    auto coef = polynomial_product(factors);
    Combination<mint> comb(n + 1);
    mint ans = 0;
    // E[T] = Σ_{t>=0} P(t 回引いても未収集のラベルがある)。
    // この確率を包除すると、合計 s 枚の集合の項は Σ_t (1-s/n)^t = n/s。包除の符号は係数の逆。
    for (int s = 1; s <= n; ++s) ans -= coef[s] * comb.inv(s);
    std::cout << n * ans << '\n';
}
