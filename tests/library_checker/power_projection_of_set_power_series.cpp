#include "math/modint.hpp"
#include "math/polynomial/set_power_series_projection.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<mint> s(1 << n), w(1 << n);
    for (auto& x : s) std::cin >> x;
    for (auto& x : w) std::cin >> x;
    auto c = set_power_series_projection(s, w, m);
    for (int i = 0; i < m; ++i) std::cout << c[i] << (i + 1 == m ? '\n' : ' ');
    if (m == 0) std::cout << '\n';
}
