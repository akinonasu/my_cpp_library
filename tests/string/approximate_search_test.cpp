#include "string/matching/approximate_search.hpp"
#include "string/sequence/edit_distance.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <string>
#include <string_view>
#include <vector>

// 右端ごとの最小距離を通常の DP で求め、短い列は全区間の edit_distance でも照合する。
void check(std::string_view s, std::string_view t) {
    int n = int(s.size()), m = int(t.size());
    std::vector<int> dp(m + 1), best{m};
    for (int j = 0; j <= m; ++j) dp[j] = j;
    for (int i = 0; i < n; ++i) {
        int diag = 0;
        for (int j = 1; j <= m; ++j) {
            int prev = dp[j];
            dp[j] = std::min({diag + (s[i] != t[j - 1]), dp[j - 1] + 1, prev + 1});
            diag = prev;
        }
        best.push_back(dp[m]);
        if (n <= 7) {
            int expected = m;
            for (int l = 0; l <= i; ++l)
                expected = std::min(expected, edit_distance(s.substr(l, i + 1 - l), t));
            assert(best.back() == expected);
        }
    }
    for (int k = 0; k <= m + 1; ++k) {
        std::vector<int> ends;
        for (int i = 0; i <= n; ++i)
            if (best[i] <= k) ends.push_back(i);
        assert(approximate_search(s, t, k) == ends);
    }
}

std::string binary(int id) {
    std::string s;
    for (; id > 1; id /= 2) s += "ab"[id % 2];
    return s;
}

int main() {
    for (int a = 1; a < 256; ++a)
        for (int b = 1; b < 128; ++b) check(binary(a), binary(b));
    std::string bytes;
    for (int c = 0; c < 256; ++c) bytes += char(c);
    check(bytes, bytes.substr(192, 64));
    check(bytes, bytes.substr(0, 63));
    check(std::string(128, '\0'), std::string(64, '\0'));
    assert((approximate_search("ab", "", std::numeric_limits<int>::max()) == std::vector<int>{0, 1, 2}));

    std::mt19937 rng(1109);
    for (int trial = 0; trial < 1000; ++trial) {
        std::string text(rng() % 150, ' '), pattern(rng() % 65, ' ');
        int sigma = trial % 2 ? 3 : 256;
        for (auto& c : text) c = char(rng() % sigma);
        for (auto& c : pattern) c = char(rng() % sigma);
        check(text, pattern);
    }
    auto ends = approximate_search(std::string(200000, 'x'), std::string(64, 'x'), 1);
    assert(ends.size() == 200000 - 62 && ends.front() == 63 && ends.back() == 200000);
}
