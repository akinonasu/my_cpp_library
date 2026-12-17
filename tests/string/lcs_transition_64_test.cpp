#include "string/lcs_transition_64.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>
#include <string>
#include <string_view>
#include <vector>

// 通常の LCS DP と、本文の各接頭辞で長さだけでなく行の差分も照合する。
void check(std::string_view pattern, std::string_view text) {
    int n = int(pattern.size());
    LcsTransition64 lcs(pattern);
    std::uint64_t state = 0;
    assert(lcs.length(state) == 0);
    std::vector<int> dp(n + 1), next(n + 1);
    for (char c : text) {
        std::uint64_t expected = 0;
        for (int i = 0; i < n; ++i) {
            next[i + 1] = std::max(dp[i + 1], next[i]);
            if (pattern[i] == c) next[i + 1] = std::max(next[i + 1], dp[i] + 1);
            if (next[i + 1] != next[i]) expected |= std::uint64_t{1} << i;
        }
        dp.swap(next);
        state = lcs.next(state, c);
        assert(state == expected);
        assert(lcs.length(state) == dp[n]);
    }
}

int main() {
    LcsTransition64 lcs("aba");
    lcs.dump();
    auto first = lcs.next(0, 'a');
    assert(first == 1);
    assert(lcs.next(first, 'b') == 3);
    assert(lcs.next(first, 'a') == 5);
    assert(lcs.next(first, 'x') == first);

    check("", "abc");
    check("x", "");
    check(std::string(64, 'a'), std::string(100, 'a'));
    check(std::string(63, '\0') + '\xff', std::string("\xff\0\xff", 3));

    std::vector<std::string> words{""};
    for (int n = 1; n <= 6; ++n) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::string word(n, 'a');
            for (int i = 0; i < n; ++i) word[i] += (mask >> i) & 1;
            words.push_back(word);
        }
    }
    for (const auto& s : words) {
        for (const auto& t : words) check(s, t);
    }

    std::mt19937 rng(391);
    for (int n = 0; n <= 64; ++n) {
        for (int sigma : {2, 7, 256}) {
            for (int test = 0; test < 10; ++test) {
                std::string s(n, ' '), t(100, ' ');
                for (char& c : s) c = char(rng() % sigma);
                for (char& c : t) c = char(rng() % sigma);
                check(s, t);
            }
        }
    }
}
