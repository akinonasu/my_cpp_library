#include "math/convolution/divisor_convolution.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    int m = *std::max_element(a.begin(), a.end());
    std::vector<mint> w(m);
    mint diagonal = 0;
    for (int x : a) {
        w[x - 1] += x;
        diagonal += x;
    }

    // lcm(x, y) = xy / gcd(x, y)。gcd が d の組について積 xy を集める。
    auto c = gcd_convolution(w, w);
    mint ans = 0;
    for (int d = 1; d <= m; ++d) ans += c[d - 1] / d;
    // 順序付き・自己ペア込みから、異なる2位置の順序なしの組に直す。
    std::cout << (ans - diagonal) / 2 << '\n';
}
