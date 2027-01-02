#include "math/combination.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    int sz = 2 * n;
    std::vector<std::vector<bool>> can(sz, std::vector<bool>(sz));
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        can[a - 1][b - 1] = true;
    }
    Combination<mint> comb(n + 1);
    std::vector<std::vector<mint>> dp(sz + 1, std::vector<mint>(sz + 1));
    for (int i = 0; i <= sz; ++i) dp[i][i] = 1;
    for (int len = 2; len <= sz; len += 2) {
        for (int l = 0; l + len <= sz; ++l) {
            int r = l + len;
            for (int k = l + 1; k < r; k += 2) {
                if (!can[l][k]) continue;
                // l の相手を k とする。内側のペアを消した後に (l,k) を消す。
                // この操作列と右側の操作列を、互いの順序を保って混ぜる。
                dp[l][r] += dp[l + 1][k] * dp[k + 1][r] * comb.C(len / 2, (k - l + 1) / 2);
            }
        }
    }
    std::cout << dp[0][sz].val() << '\n';
}
