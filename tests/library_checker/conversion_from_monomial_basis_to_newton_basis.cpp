#include <iostream>
#include <vector>
#include "math/polynomial/newton_basis.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> a(n), p(n);
    for (int& x : a) std::cin >> x;
    for (int& x : p) std::cin >> x;
    auto b = monomial_to_newton(a, p);
    for (int i = 0; i < n; ++i) std::cout << b[i] << (i + 1 == n ? '\n' : ' ');
    if (!n) std::cout << '\n';
}
