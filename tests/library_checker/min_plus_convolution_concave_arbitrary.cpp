#include "math/convolution/min_plus_convolution.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<long> a(n), b(m);
    for (long& x : a) std::cin >> x;
    for (long& x : b) std::cin >> x;
    auto c = min_plus_convolution_concave_arbitrary(a, b);
    for (int k = 0; k < int(c.size()); ++k) std::cout << c[k] << (k + 1 == int(c.size()) ? '\n' : ' ');
}
