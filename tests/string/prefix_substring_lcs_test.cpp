#include "string/prefix_substring_lcs.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <string>
#include <string_view>
#include <vector>

// 左端を固定した通常の LCS の DP と、空区間を含む全クエリで照合する。
void check(std::string_view s, std::string_view t) {
    int m = int(s.size()), n = int(t.size());
    std::vector<std::array<int, 3>> queries;
    std::vector<int> expected;
    for (int l = 0; l <= n; ++l) {
        std::vector dp(m + 1, std::vector<int>(n + 1));
        for (int a = 0; a <= m; ++a) {
            for (int r = l; r <= n; ++r) {
                if (a > 0 && r > l) {
                    dp[a][r] = std::max(dp[a - 1][r], dp[a][r - 1]);
                    if (s[a - 1] == t[r - 1]) dp[a][r] = std::max(dp[a][r], dp[a - 1][r - 1] + 1);
                }
                queries.push_back({a, l, r});
                expected.push_back(dp[a][r]);
            }
        }
    }
    assert(prefix_substring_lcs(s, t, queries) == expected);
}

int main() {
    assert(prefix_substring_lcs("ab", "ba", {}).empty());
    assert((prefix_substring_lcs("abc", "xadbc", {{3, 1, 5}, {1, 2, 5}, {0, 0, 5}, {3, 1, 5}, {2, 3, 3}}) == std::vector{3, 0, 0, 3, 0}));
    check("mississippi", "impossible");
    check("abcde", "fghij");
    std::vector<std::string> words;
    for (int n = 0; n <= 5; ++n) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::string s(n, 'a');
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) s[i] = 'b';
            }
            words.push_back(s);
        }
    }
    for (const auto& s : words) {
        for (const auto& t : words) check(s, t);
    }
}
