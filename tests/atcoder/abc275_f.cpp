#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    constexpr int inf = 1'000'000'000;
    // 今まで残した総和 s と、直前の要素を残したか削除したかで分類。
    std::vector<std::array<int, 2>> dp(m + 1, {inf, inf});
    dp[0][0] = 0;
    for (int i = 0; i < n; ++i) {
        int a;
        std::cin >> a;
        std::vector<std::array<int, 2>> next(m + 1, {inf, inf});
        for (int s = 0; s <= m; ++s) {
            // 削除区間を新しく開始するときだけ操作数が1増える。
            next[s][1] = std::min(dp[s][0] + 1, dp[s][1]);
            if (s + a <= m) next[s + a][0] = std::min(dp[s][0], dp[s][1]);
        }
        dp.swap(next);
    }
    for (int s = 1; s <= m; ++s) {
        int ans = std::min(dp[s][0], dp[s][1]);
        std::cout << (ans >= inf ? -1 : ans) << '\n';
    }
}
