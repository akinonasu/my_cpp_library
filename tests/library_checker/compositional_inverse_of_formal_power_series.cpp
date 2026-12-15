#include "math/polynomial/fps_compositional_inverse.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> f(n);
    for (int& x : f) std::cin >> x;
    auto g = fps_compositional_inverse(f, n);
    for (int i = 0; i < n; ++i) std::cout << g[i] << (i + 1 == n ? '\n' : ' ');
}
