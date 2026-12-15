#include "math/polynomial/fps_inv_2d.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n * m);
    for (int& x : a) std::cin >> x;
    auto g = fps_inv_2d(a, n, m);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) std::cout << g[i * m + j] << (j + 1 == m ? '\n' : ' ');
}
