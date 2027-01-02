#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, x;
    std::cin >> n >> x;
    std::vector<long double> prob(n + 1);
    prob[0] = 1;
    for (int i = 1; i <= n; ++i) {
        int p;
        std::cin >> p;
        long double q = p / 100.0L;
        // 1パック中のレア枚数の確率分布。
        for (int j = i; j >= 0; --j) prob[j] = prob[j] * (1 - q) + (j ? prob[j - 1] * q : 0);
    }
    std::vector<long double> dp(x + 1);
    for (int need = 1; need <= x; ++need) {
        long double v = 1;
        for (int j = 1; j <= n && j < need; ++j) v += prob[j] * dp[need - j];
        // 0枚のとき同じ状態へ戻る項を移項してから計算する。
        dp[need] = v / (1 - prob[0]);
    }
    std::cout << std::fixed << std::setprecision(8) << dp[x] << '\n';
}
