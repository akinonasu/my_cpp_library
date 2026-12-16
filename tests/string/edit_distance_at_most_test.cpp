#include "string/edit_distance.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <string>
#include <vector>

// 帯を絞らない二次元 DP を正解とする。
int naive(const std::string& s, const std::string& t) {
    int n = int(s.size()), m = int(t.size());
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1));
    for (int i = 0; i <= n; ++i) dp[i][0] = i;
    for (int j = 0; j <= m; ++j) dp[0][j] = j;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int cost = s[i - 1] != t[j - 1];
            dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1, dp[i - 1][j - 1] + cost});
        }
    }
    return dp[n][m];
}

std::string binary(int id) {
    std::string s;
    for (; id > 1; id /= 2) s += "ab"[id % 2];
    return s;
}

int main() {
    for (int i = 1; i < 256; ++i) {
        for (int j = 1; j < 256; ++j) {
            auto s = binary(i), t = binary(j);
            int dist = naive(s, t);
            for (int k = -1; k <= 8; ++k) assert(edit_distance_at_most(s, t, k) == (dist <= k));
        }
    }
    std::mt19937 rng(386);
    for (int trial = 0; trial < 500; ++trial) {
        std::string s(rng() % 150, ' '), t(rng() % 150, ' ');
        int sigma = trial % 2 ? 3 : 256;
        for (char& c : s) c = char(rng() % sigma);
        for (char& c : t) c = char(rng() % sigma);
        int dist = naive(s, t);
        assert(edit_distance(s, t) == dist);
        for (int k : {dist - 1, dist, dist + 1, int(rng() % 150)}) {
            assert(edit_distance_at_most(s, t, k) == (dist <= k));
            assert(edit_distance_at_most(t, s, k) == (dist <= k));
        }
    }
    assert(!edit_distance_at_most("", "", std::numeric_limits<int>::min()));
    assert(edit_distance_at_most("a", "abc", std::numeric_limits<int>::max()));

    // 先頭と末尾に 10 文字ずつ差があり、帯の端まで寄せてから戻す必要がある。
    std::string middle(499990, 'a');
    for (int i = 0; i < int(middle.size()); ++i) middle[i] = char('d' + i % 13);
    auto s = std::string(10, 'b') + middle, t = middle + std::string(10, 'c');
    assert(edit_distance_at_most(s, t, 20));
    assert(!edit_distance_at_most(s, t, 19));
    assert(!edit_distance_at_most(s, std::string(500000, 'x'), 20));
}
