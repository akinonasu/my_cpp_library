#include "math/kth_root_mod.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        int k, y, p;
        std::cin >> k >> y >> p;
        std::cout << kth_root_mod(k, y, p) << '\n';
    }
}
