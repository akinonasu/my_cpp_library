#include "math/modular/mod_sqrt.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        long y, p;
        std::cin >> y >> p;
        std::cout << mod_sqrt(y, p) << '\n';
    }
}
