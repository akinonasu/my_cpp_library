#include "math/polynomial/fps_composition.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> f(n), g(n);
    for (int& x : f) std::cin >> x;
    for (int& x : g) std::cin >> x;
    auto h = fps_compose(f, g, n);
    for (int i = 0; i < n; ++i) std::cout << h[i] << (i + 1 == n ? '\n' : ' ');
}
