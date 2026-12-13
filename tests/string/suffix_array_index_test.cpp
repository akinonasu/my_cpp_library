#include "string/suffix/suffix_array_index.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <string>
#include <string_view>
#include <vector>

void check(std::string_view s, std::mt19937& rng) {
    SuffixArrayIndex idx(s);
    int n = int(s.size());
    std::vector<int> sa(n);
    std::iota(sa.begin(), sa.end(), 0);
    std::sort(sa.begin(), sa.end(), [&](int i, int j) { return s.substr(i) < s.substr(j); });
    assert(idx.sa() == sa);
    auto search = [&](std::string_view p) {
        int a = 0, b = 0;
        for (int i : sa) {
            auto pre = s.substr(i, p.size());
            a += pre < p;
            b += pre <= p;
        }
        assert(idx.equal_range(p) == std::pair(a, b));
    };
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
            int h = 0;
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
            assert(idx.lcp(i, j) == h);
            int r = i + int(rng() % (n - i + 1)), b = j + int(rng() % (n - j + 1));
            int d = s.substr(i, r - i).compare(s.substr(j, b - j));
            assert(idx.compare(i, r, j, b) == (d > 0) - (d < 0));
            if (i <= j) {
                auto p = s.substr(i, j - i);
                search(p);
                search(std::string(p) + char(rng() % 256));
            }
        }
    }
}

int main() {
    std::mt19937 rng(8454);
    for (int n = 0; n <= 9; ++n) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::string s(n, 'a');
            for (int i = 0; i < n; ++i) s[i] += (mask >> i) & 1;
            check(s, rng);
        }
    }
    for (int t = 0; t < 250; ++t) {
        std::string s(rng() % 40, 'a');
        for (char& c : s) c = char(rng() % (t % 2 ? 256 : 4));
        check(s, rng);
    }
    SuffixArrayIndex idx(std::string("banana"));
    idx.dump();
    assert(idx.lcp(1, 3) == 3);
    assert(idx.compare(1, 4, 3, 6) == 0);
    int n = 200000;
    SuffixArrayIndex large(std::string(n, 'a'));
    assert(large.lcp(0, 1) == n - 1);
    assert(large.equal_range(std::string(n / 2, 'a')) == std::pair(n / 2 - 1, n));
    assert(large.equal_range(std::string(n, 'a') + 'b') == std::pair(n, n));
}
