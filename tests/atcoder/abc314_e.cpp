#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> c(n), p(n);
    std::vector<std::vector<int>> positive(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> c[i] >> p[i];
        for (int j = 0; j < p[i]; ++j) {
            int s;
            std::cin >> s;
            if (s > 0) positive[i].push_back(s);
        }
    }
    std::vector<long double> dp(m + 1);
    for (int need = 1; need <= m; ++need) {
        dp[need] = std::numeric_limits<long double>::infinity();
        for (int i = 0; i < n; ++i) {
            // ルーレットごとに自己ループを取り除いた候補を比較する。
            long double v = 1.0L * c[i] * p[i];
            for (int s : positive[i]) v += dp[std::max(0, need - s)];
            dp[need] = std::min(dp[need], v / positive[i].size());
        }
    }
    std::cout << std::fixed << std::setprecision(8) << dp[m] << '\n';
}
