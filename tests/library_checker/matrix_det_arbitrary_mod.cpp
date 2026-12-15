#include "math/matrix_det_arbitrary_mod.hpp"

#include <iostream>
#include <vector>

// 法が合成数でも、逆元を使わずに行列式を求める。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, mod;
    std::cin >> n >> mod;
    std::vector<std::vector<int>> a(n, std::vector<int>(n));
    for (auto& row : a)
        for (int& x : row) std::cin >> x;
    std::cout << matrix_det_arbitrary_mod(a, mod) << '\n';
}
