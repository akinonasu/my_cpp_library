#include "graph/hungarian.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<long>> cost(n, std::vector<long>(n));
    for (auto& row : cost)
        for (long& x : row) std::cin >> x;

    // 総費用の絶対値は最大でも 500 × 10^9 なので long に収まる。
    auto [value, p] = hungarian(cost);
    std::cout << long(value) << '\n';
    for (int i = 0; i < n; ++i) {
        if (i) std::cout << ' ';
        std::cout << p[i];
    }
    std::cout << '\n';
}
