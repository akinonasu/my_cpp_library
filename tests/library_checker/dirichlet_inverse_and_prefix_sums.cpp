#include "math/convolution/dirichlet_inverse.hpp"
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
        std::vector<mint> f(m);
        for (auto& x : f) std::cin >> x;
        auto g = dirichlet_inverse_prefix_sums(n, f);
        for (int i = 0; i < m; ++i) std::cout << g[i] << (i + 1 == m ? '\n' : ' ');
    }
}
