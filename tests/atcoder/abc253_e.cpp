#include "algorithm/prefix_sums.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<mint> dp(m, 1);
    for (int i = 1; i < n; ++i) {
        auto p = prefix_sums<mint>(dp);
        for (int v = 0; v < m; ++v) {
            // 直前の値との距離が k 未満となる範囲だけを全体の和から引く。
            dp[v] = p.back();
            if (k != 0) dp[v] -= p[std::min(m, v + k)] - p[std::max(0, v - k + 1)];
        }
    }
    std::cout << prefix_sums<mint>(dp).back().val() << '\n';
}
