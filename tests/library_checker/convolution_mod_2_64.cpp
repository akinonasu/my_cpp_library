#include "math/convolution/convolution_mod_2_64.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<std::uint64_t> a(n), b(m);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    auto c = convolution_mod_2_64(a, b);
    for (int i = 0; i < int(c.size()); ++i) std::cout << c[i] << (i + 1 == int(c.size()) ? '\n' : ' ');
}
