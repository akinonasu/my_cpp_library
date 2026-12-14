#include "math/floor_sum.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        long n, m, a, b;
        std::cin >> n >> m >> a >> b;
        // 0 <= a, b < m より、総和は n(n-1)/2 以下で long に収まる。
        std::cout << floor_sum(n, m, a, b) << '\n';
    }
}
