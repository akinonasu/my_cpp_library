#include "data_structure/distinct_top_k.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    // dp[j]: j 個取り除いたときの末尾色別の上位 2 件。次の色と違う最良の遷移元が分かる。
    using Top = monoid::DistinctTopK<2>;
    std::vector<Top> dp(k + 1);
    dp[0].add(0, 0); // 何も残していない状態
    for (int i = 0; i < n; ++i) {
        int c, v;
        std::cin >> c >> v;
        for (int j = std::min(k, i + 1); j >= 0; --j) {
            Top next = j == 0 ? Top{} : dp[j - 1]; // 今の球を取り除く
            for (auto [last, sum] : dp[j]) {
                if (last == c) continue;
                next.add(c, sum + v); // 今の球を残す
                break;
            }
            dp[j] = next;
        }
    }
    std::cout << (dp[k].size() ? dp[k][0].second : -1) << '\n';
}
