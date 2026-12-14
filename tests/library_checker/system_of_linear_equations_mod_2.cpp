#include "math/solve_gf2.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<std::string> a(n);
    for (auto& row : a) std::cin >> row;
    std::vector<int> b(n);
    for (int& x : b) {
        char c;
        std::cin >> c;
        x = c - '0';
    }
    auto result = solve_gf2_space(m, a, b);
    if (!result.solvable) {
        std::cout << "-1\n";
        return 0;
    }
    std::cout << result.basis.size() << '\n';
    for (int x : result.x) std::cout << x;
    std::cout << '\n';
    for (const auto& v : result.basis) std::cout << v << '\n';
}
