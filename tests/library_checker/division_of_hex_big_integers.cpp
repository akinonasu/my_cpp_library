#include "math/big_integer_division.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        std::string a, b;
        std::cin >> a >> b;
        auto [q, r] = big_integer_divmod<16>(a, b);
        std::cout << q << ' ' << r << '\n';
    }
}
