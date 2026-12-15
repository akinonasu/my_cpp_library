#include "math/convolution/multivariate_convolution_cyclic.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int p, k;
    std::cin >> p >> k;
    std::vector<int> shape(k);
    int n = 1;
    for (int& d : shape) {
        std::cin >> d;
        n *= d;
    }
    std::vector<int> a(n), b(n);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;
    auto c = multivariate_convolution_cyclic(a, b, shape, p);
    for (int i = 0; i < n; ++i) std::cout << c[i] << (i + 1 == n ? '\n' : ' ');
}
