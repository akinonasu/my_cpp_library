#include "math/polynomial/polynomial_root_finding.hpp"
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> f(n + 1);
    for (int& x : f) std::cin >> x;
    auto roots = polynomial_roots(f);
    std::cout << roots.size() << '\n';
    for (int i = 0; i < int(roots.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << roots[i];
    }
    std::cout << '\n';
}
