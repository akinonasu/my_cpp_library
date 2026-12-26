// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/modular_inversions
#include "math/floor_sum_moments.hpp"
#include <cassert>
#include <iostream>

void solve() {
    long n, m, a, b;
    std::cin >> n >> m >> a >> b;
    auto p = floor_sum_moments(n, m, a, b);
    auto d = floor_sum_moments(n, m, a, 0);
    __int128_t ans = 2 * p.weighted_sum - (n - 1) * p.sum - n * d.sum + d.weighted_sum;
    assert(0 <= ans && ans <= __int128_t(n) * (n - 1) / 2);
    std::cout << long(ans) << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) solve();
}
