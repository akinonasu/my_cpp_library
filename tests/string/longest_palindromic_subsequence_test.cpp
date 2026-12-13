#include "string/palindrome/longest_palindromic_subsequence.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <random>
#include <string>
#include <string_view>

int brute(std::string_view s) {
    int n = int(s.size()), best = 0;
    for (unsigned mask = 1; mask < (1U << n); ++mask) {
        if (std::popcount(mask) <= best) continue;
        std::string t;
        for (int j = 0; j < n; ++j) {
            if (mask >> j & 1U) t += s[j];
        }
        if (std::equal(t.begin(), t.end(), t.rbegin())) best = int(t.size());
    }
    return best;
}

void check(std::string_view s, int expected = -1) {
    auto ans = longest_palindromic_subsequence(s);
    if (expected == -1) expected = brute(s);
    assert(int(ans.size()) == expected);
    for (int i = 0; i < expected; ++i) {
        assert(0 <= ans[i] && ans[i] < int(s.size()));
        if (i) assert(ans[i - 1] < ans[i]);
    }
    for (int i = 0; i < expected; ++i) assert(s[ans[i]] == s[ans[expected - 1 - i]]);
}

int main() {
    check("bbbab");
    check("abcde");
    check(std::string("\0\xff\0\xff\0", 5));
    for (int n = 0, words = 1; n <= 8; ++n, words *= 3) {
        for (int m = 0; m < words; ++m) {
            std::string s(n, 'a');
            int v = m;
            for (char& c : s) {
                c += v % 3;
                v /= 3;
            }
            check(s);
        }
    }
    std::mt19937 rng(484);
    for (int it = 0; it < 500; ++it) {
        std::string s(rng() % 15, 0);
        for (char& c : s) c = char(rng() % (it % 2 ? 256 : 4));
        check(s);
    }
    std::string alternating;
    for (int i = 0; i < 2000; ++i) alternating += "ab";
    check(alternating, 3999);
    check(std::string(4000, 'a'), 4000);
}
