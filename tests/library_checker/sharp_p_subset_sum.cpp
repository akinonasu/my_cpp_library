#include "math/combination.hpp"
#include "math/polynomial/formal_power_series.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, t;
    std::cin >> n >> t;
    std::vector<int> count(t + 1);
    for (int i = 0; i < n; ++i) {
        int s;
        std::cin >> s;
        ++count[s];
    }

    // ∏(1 + x^s) の対数を作る。log(1 + x^s) の sk 次係数は (-1)^(k-1) / k。
    Combination<mint> comb(t + 1);
    std::vector<int> f(t + 1);
    for (int s = 1; s <= t; ++s) {
        if (count[s] == 0) continue;
        for (int k = 1; s * k <= t; ++k) {
            mint term = count[s] * comb.inv(k);
            if (k % 2 == 0) term = -term;
            f[s * k] = (f[s * k] + term).val();
        }
    }
    auto p = fps_exp(f, t + 1);
    for (int i = 1; i <= t; ++i) std::cout << p[i] << (i == t ? '\n' : ' ');
}
