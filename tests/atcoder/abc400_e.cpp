#include "math/prime.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 指数がすべて偶数なら平方数。平方根も素因数の種類は同じで、10^6 以下。
    constexpr int limit = 1'000'000;
    PrimeSieve sieve(limit);
    std::vector<long> candidates;
    for (int x = 1; x <= limit; ++x) {
        if (sieve.factorize(x).size() == 2) candidates.push_back(long(x) * x);
    }

    int q;
    std::cin >> q;
    while (q--) {
        long a;
        std::cin >> a;
        // a >= 36 なので、a 以下の候補が必ずある。
        auto it = std::upper_bound(candidates.begin(), candidates.end(), a);
        std::cout << *std::prev(it) << '\n';
    }
}
