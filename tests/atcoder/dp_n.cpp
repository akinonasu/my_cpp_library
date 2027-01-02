#include "algorithm/prefix_sums.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;
    auto p = prefix_sums(a);
    // dp[l][r]: 半開区間 [l,r) を1個にまとめる最小費用。最後の合体位置で分ける。
    std::vector<std::vector<long>> dp(n + 1, std::vector<long>(n + 1));
    constexpr long inf = std::numeric_limits<long>::max() / 4;
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len;
            dp[l][r] = inf;
            for (int k = l + 1; k < r; ++k) {
                dp[l][r] = std::min(dp[l][r], dp[l][k] + dp[k][r] + p[r] - p[l]);
            }
        }
    }
    std::cout << dp[0][n] << '\n';
}
