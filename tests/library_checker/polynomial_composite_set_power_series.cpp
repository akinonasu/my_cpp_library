#include "math/modint.hpp"
#include "math/polynomial/set_power_series_composition.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m, n;
    std::cin >> m >> n;
    std::vector<mint> f(m), s(1 << n);
    for (auto& x : f) std::cin >> x;
    for (auto& x : s) std::cin >> x;
    auto c = set_power_series_composition(f, s);
    for (int i = 0; i < (1 << n); ++i) std::cout << c[i] << (i + 1 == (1 << n) ? '\n' : ' ');
}
