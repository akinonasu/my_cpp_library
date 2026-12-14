#include "math/polynomial/formal_power_series.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    // 非零項を次数の位置に置き、形式的冪級数の平方根を 1 つ求める。
    std::vector<int> a(n);
    while (k--) {
        int i;
        std::cin >> i >> a[i];
    }
    auto [ok, b] = fps_sqrt(a, n);
    if (!ok) {
        std::cout << -1 << '\n';
        return 0;
    }
    for (int i = 0; i < n; ++i) std::cout << b[i] << (i + 1 == n ? '\n' : ' ');
}
