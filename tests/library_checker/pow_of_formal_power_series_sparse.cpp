#include "math/polynomial/formal_power_series.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    long m;
    std::cin >> n >> k >> m;
    // 非零項を次数の位置に置き、形式的冪級数の m 乗を求める。
    std::vector<int> a(n);
    while (k--) {
        int i;
        std::cin >> i >> a[i];
    }
    auto b = fps_pow(a, m, n);
    for (int i = 0; i < n; ++i) std::cout << b[i] << (i + 1 == n ? '\n' : ' ');
}
