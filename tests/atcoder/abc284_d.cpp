#include "math/prime.hpp"

#include <iostream>
#include <utility>

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        long n;
        std::cin >> n;

        // p²q なので素因数は必ず 2 種類。大小ではなく、指数が 2 の方を先に出力する。
        auto factors = prime::factorize(n);
        if (factors[0].second != 2) std::swap(factors[0], factors[1]);
        std::cout << factors[0].first << ' ' << factors[1].first << '\n';
    }
}
