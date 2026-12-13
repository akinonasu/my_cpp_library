#include "math/prime/prime.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    while (q--) {
        long a;
        std::cin >> a;
        auto factors = prime::factorize(a);
        int count = 0;
        for (auto [p, e] : factors) count += e;
        std::cout << count;
        for (auto [p, e] : factors) {
            for (int i = 0; i < e; ++i) std::cout << ' ' << p;
        }
        std::cout << '\n';
    }
}
