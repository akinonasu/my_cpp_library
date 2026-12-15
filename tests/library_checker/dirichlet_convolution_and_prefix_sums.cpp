#include "math/convolution/dirichlet_convolution.hpp"
#include "math/kth_root_integer.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        long n;
        std::cin >> n;
        long s = kth_root_integer(n);
        int m = int(s + n / (s + 1));
        std::vector<mint> f(m), g(m);
        for (auto& x : f) std::cin >> x;
        for (auto& x : g) std::cin >> x;
        auto h = dirichlet_convolution_prefix_sums(n, f, g);
        for (int i = 0; i < m; ++i) std::cout << h[i] << (i + 1 == m ? '\n' : ' ');
    }
}
