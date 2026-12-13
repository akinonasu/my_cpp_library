#include "math/power/kth_root_integer.hpp"

#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        std::uint64_t a;
        int k;
        std::cin >> a >> k;
        std::cout << kth_root_integer(a, k) << '\n';
    }
}
