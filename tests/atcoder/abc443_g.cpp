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

        // 0 <= k < M なので、Ak+B に M-1-k を足すと、余りが k より大きいときだけ商が 1 増える。
        std::cout << floor_sum(n, m, a - 1, b + m - 1) - floor_sum(n, m, a, b) << '\n';
    }
}
