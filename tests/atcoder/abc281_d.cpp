#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k, d;
    std::cin >> n >> k >> d;
    // dp[j][r]: ちょうど j 個選び、総和が r mod d になる最大の総和。
    std::vector<std::vector<long>> dp(k + 1, std::vector<long>(d, -1));
    dp[0][0] = 0;
    for (int i = 0; i < n; ++i) {
        long a;
        std::cin >> a;
        for (int j = std::min(k, i + 1); j >= 1; --j) {
            for (int r = 0; r < d; ++r) {
                if (dp[j - 1][r] < 0) continue;
                int nr = int((r + a) % d);
                dp[j][nr] = std::max(dp[j][nr], dp[j - 1][r] + a);
            }
        }
    }
    std::cout << dp[k][0] << '\n';
}
