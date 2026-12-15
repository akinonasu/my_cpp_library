#include "math/tetration_mod.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    while (q--) {
        int a, h, m;
        std::cin >> a >> h >> m;
        std::cout << tetration_mod(a, h, m) << '\n';
    }
}
