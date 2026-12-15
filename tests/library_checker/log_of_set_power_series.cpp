#include "math/modint.hpp"
#include "math/polynomial/set_power_series_log.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<mint> a(1 << n);
    for (auto& x : a) std::cin >> x;
    auto c = set_power_series_log(a);
    for (int i = 0; i < (1 << n); ++i) std::cout << c[i] << (i + 1 == (1 << n) ? '\n' : ' ');
}
