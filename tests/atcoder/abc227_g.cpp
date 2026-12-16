#include "math/modint.hpp"
#include "math/prime.hpp"

#include <iostream>
#include <vector>

int main() {
    long n;
    int k;
    std::cin >> n >> k;

    // 分子 (n-k+1)...n と分母 k! の素因数の指数を引き算する。
    std::vector<int> exponent(k + 1);
    mint ans = 1;
    prime::factorize_range(n - k + 1, n + 1, [&](long, long p, int e) {
        // p > k の倍数は分子に高々 1 個、分母にはないので、その場で約数の選び方を掛ける。
        if (p > k) {
            ans *= e + 1;
        } else {
            exponent[p] += e;
        }
    });
    prime::factorize_range(1, k + 1, [&](long, long p, int e) { exponent[p] -= e; });
    for (int e : exponent) ans *= e + 1;
    std::cout << ans << '\n';
}
