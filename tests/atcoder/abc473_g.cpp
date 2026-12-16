#include "math/modint.hpp"
#include "math/polynomial/polynomial_product.hpp"

#include <iostream>
#include <vector>

int main() {
    int n, k;
    std::cin >> n >> k;
    if (k >= 2 * n) {
        std::cout << 0 << '\n';
        return 0;
    }

    // 次の番号の場所を知っていれば食べ、知らなければ未確認のカードをめくる。初見順は一様な順列。
    // 1,...,i-1 の初見順に i を挿入する。末尾なら初見で食べられ、他の i-1 箇所ならもう 1 回必要。
    std::vector<std::vector<mint>> factors;
    factors.reserve(n - 1);
    mint fact = 1;
    for (int i = 2; i <= n; ++i) {
        factors.push_back({1, i - 1});
        fact *= i;
    }
    auto ways = polynomial_product(factors);
    std::cout << ways[k - n] / fact << '\n';
}
