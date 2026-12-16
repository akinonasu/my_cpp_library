#include "math/combination.hpp"
#include "math/polynomial/polynomial_product.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> balls(n + 1), guesses(n + 1);
    for (int i = 0; i < n; ++i) {
        int c;
        std::cin >> c;
        ++balls[c];
    }
    for (int i = 0; i < n; ++i) {
        int g;
        std::cin >> g;
        ++guesses[g];
    }

    // 色 c の一致を t 個指定するには、t 回の操作を選んで相異なる t 個のボールを割り当てる。
    Combination<mint> comb(n + 1);
    std::vector<std::vector<mint>> factors;
    for (int c = 1; c <= n; ++c) {
        int d = std::min(balls[c], guesses[c]);
        if (!d) continue;
        auto& f = factors.emplace_back(d + 1);
        for (int t = 0; t <= d; ++t) f[t] = comb.C(guesses[c], t) * comb.P(balls[c], t);
    }

    // 積の k 次係数は全色で計 k 個の一致の指定方法。残りを自由に並べ、包除原理で一致を全て除く。
    auto ways = polynomial_product(factors);
    mint ans = 0;
    for (int k = 0; k < int(ways.size()); ++k) {
        mint term = ways[k] * comb.fact(n - k);
        ans += k % 2 ? -term : term;
    }
    std::cout << ans * comb.inv_fact(n) << '\n';
}
