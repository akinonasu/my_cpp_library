#include "string/matching/z_algorithm.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    auto z = z_algorithm(s);
    for (int i = 0; i < int(z.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << z[i];
    }
    std::cout << '\n';
}
