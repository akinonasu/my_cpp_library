#include "string/palindrome/minimum_palindrome_partition.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <string>
#include <vector>

int brute(const std::string& s) {
    int n = int(s.size());
    std::vector<int> dp(n + 1, n);
    std::vector<std::vector<bool>> pal(n, std::vector<bool>(n + 1));
    dp[0] = 0;
    for (int r = 1; r <= n; ++r) {
        for (int l = 0; l < r; ++l) {
            pal[l][r] = s[l] == s[r - 1] && (r - l <= 2 || pal[l + 1][r - 1]);
            if (pal[l][r]) dp[r] = std::min(dp[r], dp[l] + 1);
        }
    }
    return dp[n];
}

template <int Sigma = 26, char Base = 'a'>
void check(const std::string& s, int expected = -1) {
    auto parts = minimum_palindrome_partition<Sigma, Base>(s);
    if (expected == -1) expected = brute(s);
    assert(int(parts.size()) == expected);
    int end = 0;
    for (auto [l, r] : parts) {
        assert(l == end && l < r && r <= int(s.size()));
        for (int i = l, j = r - 1; i < j; ++i, --j) assert(s[i] == s[j]);
        end = r;
    }
    assert(end == int(s.size()));
}

int main() {
    check("");
    check("z");
    check("abacddc");
    check("abacabadabacaba");
    check("ababbbabbababa");
    check<10, '0'>("103301009");
    for (int n = 0; n <= 13; ++n) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::string s(n, 'a');
            for (int i = 0; i < n; ++i) s[i] += (mask >> i) & 1;
            check(s);
        }
    }
    std::string bytes;
    for (int i = 0; i < 256; ++i) bytes.push_back(char(i));
    check<256, 0>(bytes);
    check<256, 0>(bytes + std::string(bytes.rbegin(), bytes.rend()));
    std::mt19937 gen(20261213);
    for (int t = 0; t < 1200; ++t) {
        std::string s(gen() % 80, 'a');
        int sigma = 2 + gen() % 5;
        for (char& c : s) c += gen() % sigma;
        check(s);
        for (char& c : s) c = char((c - 'a') * 51);
        check<256, 0>(s);
    }
    check<1>(std::string(200000, 'a'), 1);
    std::string alternating;
    for (int i = 0; i < 100000; ++i) alternating += "ab";
    check<2>(alternating, 2);
}
