#include "geometry/arg_sort.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<Point> p(n);
    for (auto& v : p) {
        long a, b;
        std::cin >> a >> b;
        v = {b, a - 1};
    }
    // f の直後に g を適用する値と逆順との差は、(B,A-1) の外積。
    // 偏角順なら選んだ関数の適用順が最適なので、あとは個数 DP。
    p = arg_sort(p);
    std::vector<long> dp(k + 1, -1);
    dp[0] = 1;
    for (auto [b, a_minus_1] : p) {
        for (int j = k; j >= 1; --j) {
            if (dp[j - 1] >= 0) dp[j] = std::max(dp[j], (a_minus_1 + 1) * dp[j - 1] + b);
        }
    }
    std::cout << dp[k] << '\n';
}
