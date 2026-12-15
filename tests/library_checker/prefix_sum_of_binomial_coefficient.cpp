#include "math/binomial_prefix_sum.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    std::vector<std::pair<int, int>> queries(t);
    for (auto& [n, k] : queries) std::cin >> n >> k;
    for (auto x : binomial_prefix_sum(queries)) std::cout << x << '\n';
}
