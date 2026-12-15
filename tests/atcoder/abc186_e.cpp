#include "math/ext_gcd.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        long n, s, k;
        std::cin >> n >> s >> k;
        // x 回後の位置は s + kx。kx ≡ -s (mod n) の最小非負解を使い、解なしなら -1。
        std::cout << linear_congruence(k, -s, n).first << '\n';
    }
}
