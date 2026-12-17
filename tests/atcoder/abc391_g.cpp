#include "math/modint.hpp"
#include "string/lcs_transition_64.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::string s;
    std::cin >> n >> m >> s;

    // 同じ LCS 長でも、s のどの接頭辞で長さが増えたかによって次の遷移が異なる。
    // この増加位置の集合を状態として、長さ i の文字列を数える。時間 O(26 M 2^N)。
    LcsTransition64 lcs(s);
    int states = 1 << n;
    std::vector<mint> dp(states);
    dp[0] = 1;
    for (int i = 0; i < m; ++i) {
        std::vector<mint> next(states);
        for (int mask = 0; mask < states; ++mask) {
            if (dp[mask] == 0) continue;
            for (char c = 'a'; c <= 'z'; ++c) next[lcs.next(mask, c)] += dp[mask];
        }
        dp.swap(next);
    }

    std::vector<mint> ans(n + 1);
    for (int mask = 0; mask < states; ++mask) ans[lcs.length(mask)] += dp[mask];
    for (int k = 0; k <= n; ++k) std::cout << ans[k] << (k == n ? '\n' : ' ');
}
