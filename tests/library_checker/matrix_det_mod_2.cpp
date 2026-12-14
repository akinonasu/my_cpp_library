#include "math/solve_gf2.hpp"

#include <iostream>
#include <string>
#include <vector>

// GF(2) では非零元が 1 のみなので、行列式が 1 になるのは階数が n のときに限る。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::string> a(n);
    for (auto& row : a) std::cin >> row;
    std::cout << (solve_gf2(n, a, std::vector<int>(n)).rank == n) << '\n';
}
