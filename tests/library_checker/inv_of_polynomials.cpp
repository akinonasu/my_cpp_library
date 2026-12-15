#include <iostream>
#include <vector>
#include "math/polynomial/polynomial_inverse.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> f(n), g(m);
    for (int& x : f) std::cin >> x;
    for (int& x : g) std::cin >> x;
    auto [ok, h] = polynomial_inverse(f, g);
    if (!ok) {
        std::cout << "-1\n";
        return 0;
    }
    std::cout << h.size() << '\n';
    for (int i = 0; i < int(h.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << h[i];
    }
    std::cout << '\n';
}
