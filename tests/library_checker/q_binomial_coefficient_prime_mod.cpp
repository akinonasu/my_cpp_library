#include "math/q_binomial_coefficient.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t, m, q;
    std::cin >> t >> m >> q;
    dmint::set_mod(m);
    int max_n = 0;
    std::vector<std::pair<int, int>> queries(t);
    for (auto& [n, k] : queries) {
        std::cin >> n >> k;
        max_n = std::max(max_n, n);
    }
    QBinomialCoefficient<dmint> comb(max_n, q);
    for (auto [n, k] : queries) std::cout << comb.C(n, k) << '\n';
}
