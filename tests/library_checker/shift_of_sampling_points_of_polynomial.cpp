#include "math/polynomial/shift_of_sampling_points.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, c;
    std::cin >> n >> m >> c;
    std::vector<int> y(n);
    for (int& x : y) std::cin >> x;
    auto ans = shift_of_sampling_points(y, c, m);
    for (int i = 0; i < m; ++i) std::cout << ans[i] << (i + 1 == m ? '\n' : ' ');
}
