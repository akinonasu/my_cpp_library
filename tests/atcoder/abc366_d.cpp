#include "algorithm/cumulative_sum_nd.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    CumulativeSumND<3> cs({n, n, n});
    for (int x = 0; x < n; ++x) {
        for (int y = 0; y < n; ++y) {
            for (int z = 0; z < n; ++z) {
                int a;
                std::cin >> a;
                cs.set({x, y, z}, a);
            }
        }
    }
    cs.build();

    int q;
    std::cin >> q;
    while (q--) {
        int lx, rx, ly, ry, lz, rz;
        std::cin >> lx >> rx >> ly >> ry >> lz >> rz;
        // 各軸の 1 始まりの閉区間 [L, R] を 0 始まりの半開区間 [L - 1, R) に直す。
        std::cout << cs.sum({lx - 1, ly - 1, lz - 1}, {rx, ry, rz}) << '\n';
    }
}
