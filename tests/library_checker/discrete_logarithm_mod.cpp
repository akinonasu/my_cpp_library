#include "math/discrete_log.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        long x, y, m;
        std::cin >> x >> y >> m;
        // 法が合成数のときや m = 1 のときも最小の非負指数を求める。
        std::cout << discrete_log(x, y, m) << '\n';
    }
}
