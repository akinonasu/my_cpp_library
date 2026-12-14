#include "math/combination.hpp"
#include "math/convolution/convolution.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    // 包除原理の和を i^n / i! と (-1)^i / i! の畳み込みにして、全ての k を一度に求める。
    Combination<mint> comb(n + 1);
    std::vector<mint> a(n + 1), b(n + 1);
    for (int i = 0; i <= n; ++i) {
        mint inv = comb.inv_fact(i);
        a[i] = mint(i).pow(n) * inv;
        b[i] = i % 2 == 0 ? inv : -inv;
    }
    auto s = convolution(a, b);
    for (int k = 0; k <= n; ++k) std::cout << s[k] << (k == n ? '\n' : ' ');
}
