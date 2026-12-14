#include "math/convolution/subset_convolution.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    mint constant;
    std::cin >> n >> constant;
    std::vector<mint> c{1};
    // 定数項は 0。変数 x を一つずつ加え、x² = 0 より exp(s + xt) = exp(s)(1 + xt)。
    for (int bit = 0; bit < n; ++bit) {
        std::vector<mint> t(1 << bit);
        for (auto& v : t) std::cin >> v;
        auto high = subset_convolution(c, t);
        c.insert(c.end(), high.begin(), high.end());
    }
    for (int i = 0; i < (1 << n); ++i) std::cout << c[i] << (i + 1 == (1 << n) ? '\n' : ' ');
}
