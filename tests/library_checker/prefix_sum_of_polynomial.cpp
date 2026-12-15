#include "math/polynomial/prefix_sum_of_polynomial.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> f(n);
    for (int& x : f) std::cin >> x;
    auto g = prefix_sum_of_polynomial(f);
    for (int i = 0; i <= n; ++i) std::cout << g[i] << (i == n ? '\n' : ' ');
}
