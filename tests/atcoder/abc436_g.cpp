#include "math/polynomial/bostan_mori.hpp"
#include "math/polynomial/polynomial_product.hpp"

#include <iostream>
#include <vector>

int main() {
    int n;
    long m;
    std::cin >> n >> m;

    // 余り M - Σ A_i x_i を重み 1 の変数にして、重みの総和をちょうど M にする。
    // 重み a の変数の母関数は 1/(1 - x^a)。分母の因子を集める。
    std::vector<std::vector<int>> factors{{1, -1}};
    for (int i = 0; i < n; ++i) {
        int a;
        std::cin >> a;
        auto& f = factors.emplace_back(a + 1);
        f[0] = 1;
        f[a] = -1;
    }

    std::cout << bostan_mori({1}, polynomial_product(factors), m) << '\n';
}
