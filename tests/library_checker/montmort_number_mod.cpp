#include "math/montmort.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    auto d = montmort_numbers_mod(n, m);
    for (int i = 1; i <= n; ++i) std::cout << d[i] << (i == n ? '\n' : ' ');
}
