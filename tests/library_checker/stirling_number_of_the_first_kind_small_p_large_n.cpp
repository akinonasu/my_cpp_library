#include "math/stirling_first_kind_small_prime.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t, p;
    std::cin >> t >> p;
    StirlingFirstKindSmallPrime s(p);
    while (t--) {
        long n, k;
        std::cin >> n >> k;
        std::cout << s.get(n, k) << '\n';
    }
}
