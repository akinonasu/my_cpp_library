#include "math/convolution/convolution.hpp"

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
    // 法は 998244353 で固定なので、任意の法に対応した畳み込みは不要。
    auto c = convolution(a, b);
    for (int i = 0; i < n + m - 1; ++i) std::cout << c[i] << (i + 1 == n + m - 1 ? '\n' : ' ');
}
