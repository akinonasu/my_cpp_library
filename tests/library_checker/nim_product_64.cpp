#include "math/nim_product.hpp"

#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        std::uint64_t a, b;
        std::cin >> a >> b;
        std::cout << nim_product(a, b) << '\n';
    }
}
