#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k, p;
    std::cin >> n >> k >> p;
    int base = p + 1, states = 1;
    for (int j = 0; j < k; ++j) states *= base;
    constexpr long inf = std::numeric_limits<long>::max() / 4;
    std::vector<long> dp(states, inf);
    dp[0] = 0;
    for (int i = 0; i < n; ++i) {
        long c;
        std::cin >> c;
        std::vector<int> a(k);
        for (int& x : a) std::cin >> x;
        auto next = dp;
        for (int s = 0; s < states; ++s) {
            if (dp[s] == inf) continue;
            int q = s, t = 0, power = 1;
            // 各パラメータは p で打ち切り、p+1 進数の1つの添字にする。
            for (int j = 0; j < k; ++j) {
                t += std::min(p, q % base + a[j]) * power;
                q /= base;
                power *= base;
            }
            next[t] = std::min(next[t], dp[s] + c);
        }
        dp.swap(next);
    }
    std::cout << (dp.back() == inf ? -1 : dp.back()) << '\n';
}
