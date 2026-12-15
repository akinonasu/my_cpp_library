#include <iostream>
#include <vector>
#include "math/polynomial/polynomial_factorization.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, p;
    std::cin >> n >> p;
    std::vector<int> f(n + 1);
    for (int& x : f) std::cin >> x;
    auto result = factorize_polynomial(f, p);
    std::cout << result.factors.size() << '\n';
    for (const auto& [g, e] : result.factors) {
        std::cout << e << ' ' << int(g.size()) - 1;
        for (int x : g) std::cout << ' ' << x;
        std::cout << '\n';
    }
}
