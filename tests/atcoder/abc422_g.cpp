#include "math/combination.hpp"
#include "math/modint.hpp"
#include "math/polynomial/polynomial_product.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> step(3);
    for (int& d : step) std::cin >> d;

    // 区別しない場合は、各箱に d 個ずつ何度でも追加できるので、合計個数を昇順に更新する。
    std::vector<mint> dp(n + 1);
    dp[0] = 1;
    for (int d : step) {
        for (int k = d; k <= n; ++k) dp[k] += dp[k - d];
    }
    std::cout << dp[n] << '\n';

    // 区別する場合は各組 (i, j, k) が n! / (i! j! k!) 通り。
    // 各箱に入れられる個数の係数を逆階乗にし、積の n 次の係数に n! を掛ける。
    Combination<mint> comb(n + 1);
    std::vector<std::vector<mint>> boxes(3, std::vector<mint>(n + 1));
    for (int i = 0; i < 3; ++i) {
        for (int k = 0; k <= n; k += step[i]) boxes[i][k] = comb.inv_fact(k);
    }
    std::cout << polynomial_product(boxes)[n] * comb.fact(n) << '\n';
}
