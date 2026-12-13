#include "math/convolution/convolution_mod.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n), b(m);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;
    auto c = convolution_mod(a, b, 1'000'000'007);
    for (int i = 0; i < n + m - 1; ++i) std::cout << c[i] << (i + 1 == n + m - 1 ? '\n' : ' ');
}
