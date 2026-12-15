#include "math/stirling_second_kind_small_prime.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t, p;
    std::cin >> t >> p;
    StirlingSecondKindSmallPrime s(p);
    while (t--) {
        long n, k;
        std::cin >> n >> k;
        std::cout << s.get(n, k) << '\n';
    }
}
