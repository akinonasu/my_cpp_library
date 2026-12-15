#include "math/permutation_group_order.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<std::vector<int>> generators(k, std::vector<int>(n));
    for (auto& p : generators)
        for (int& x : p) std::cin >> x;
    std::cout << permutation_group_order<mint>(n, generators) << '\n';
}
