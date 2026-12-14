#include "math/solve_gf2.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::string> a(n);
    for (auto& row : a) std::cin >> row;
    auto [ok, inv] = inverse_gf2(a);
    if (!ok)
        std::cout << "-1\n";
    else
        for (const auto& row : inv) std::cout << row << '\n';
}
