#include "string/matching/wildcard_search.hpp"
#include <cassert>
#include <initializer_list>
#include <random>
#include <string>
#include <vector>

void check(const std::string& s, const std::string& p, char wildcard = '?') {
    int n = int(s.size()), m = int(p.size());
    std::vector<int> ans;
    for (int i = 0; i + m <= n; ++i) {
        int j = 0;
        while (j < m && (p[j] == wildcard || p[j] == s[i + j])) ++j;
        if (j == m) ans.push_back(i);
    }
    assert(wildcard_search(s, p, wildcard) == ans);
}

int main() {
    std::vector<std::string> words{""};
    for (int i = 0; i < int(words.size()); ++i)
        if (words[i].size() < 5)
            for (char c : {'a', 'b', '?'}) words.push_back(words[i] + c);
    for (const auto& s : words)
        for (const auto& p : words)
            if (p.size() <= 4) check(s, p);
    check(std::string("\0\xff\x80\0", 4), std::string("\xff\0", 2), '\0');
    check("ab?c", "?*c", '*');
    check(std::string(200, 'x'), std::string(100, '?'));

    std::mt19937 rng(52823);
    for (int t = 0; t < 1000; ++t) {
        int n = 33 + int(rng() % 150);
        int m = 33 + int(rng() % (n - 32));
        std::string s(n, 'a');
        for (auto& c : s) c = char(rng() % (t % 2 ? 256 : 3));
        std::string p = s.substr(rng() % (n - m + 1), m);
        char w = char(rng() % 256);
        for (auto& c : p)
            if (rng() % 5 == 0) c = w;
        if (t % 3 == 0) p[rng() % m] = char(rng() % 256);
        check(s, p, w);
    }

    // 1 バイトのまま平方差を取ると総和がちょうど法に等しくなる反例。
    std::string s(15351, char(255));
    for (int x : {213, 14, 3, 2}) s += char(x);
    assert(wildcard_search(s, std::string(s.size(), '\0')).empty());

    std::string text(200000, 'x'), p(100001, '?');
    p.back() = 'b';
    text.back() = 'b';
    assert(wildcard_search(text, p) == std::vector<int>{99999});
}
