#include "string/palindrome/palindromic_tree.hpp"
#include <algorithm>
#include <cassert>
#include <map>
#include <random>
#include <string>
#include <utility>
#include <vector>

static bool palindrome(const std::string& s) {
    return std::equal(s.begin(), s.begin() + s.size() / 2, s.rbegin());
}

// 各右端ごとに全ての接尾辞を調べ、初出順・初出区間・出現回数・リンクを比較する。
template <int Sigma = 26, char Base = 'a'>
static void check(const std::string& s) {
    PalindromicTree<Sigma, Base> t;
    std::map<std::string, int> ids;
    std::vector<int> freq;
    assert(t.longest_suffix() == -1 && t.distinct_count() == 0 && t.occurrences().empty());
    for (int i = 0; i < int(s.size()); ++i) {
        int last = t.push_back(s[i]), expected = -1;
        for (int l = 0; l <= i; ++l) {
            std::string p = s.substr(l, i - l + 1);
            if (!palindrome(p)) continue;
            auto [it, fresh] = ids.emplace(p, int(ids.size()));
            int id = it->second;
            if (expected == -1) expected = id;
            if (fresh) {
                freq.push_back(0);
                assert(t.length(id) == int(p.size()));
                assert(t.first_occurrence(id) == std::pair(l, i + 1));
                int link = -1;
                for (int j = 1; j < int(p.size()); ++j) {
                    if (palindrome(p.substr(j))) {
                        link = ids.at(p.substr(j));
                        break;
                    }
                }
                assert(t.suffix_link(id) == link);
            }
            ++freq[id];
        }
        assert(last == expected && t.longest_suffix() == expected);
        assert(t.distinct_count() == int(ids.size()));
        assert(t.occurrences() == freq);
        assert(t.occurrences() == freq);
    }
    const PalindromicTree<Sigma, Base> all(s);
    assert(all.occurrences() == freq && all.longest_suffix() == t.longest_suffix());
}

int main() {
    PalindromicTree t("ababa");
    assert(t.distinct_count() == 5 && t.length(t.longest_suffix()) == 5);
    assert((t.occurrences() == std::vector<int>{3, 2, 2, 1, 1}));
    t.push_back('b');
    t.dump();
    for (int n = 0, total = 1; n <= 8; ++n, total *= 3) {
        for (int mask = 0; mask < total; ++mask) {
            std::string s(n, 'a');
            int x = mask;
            for (char& c : s) {
                c = char('a' + x % 3);
                x /= 3;
            }
            check(s);
        }
    }
    std::mt19937 rng(123456);
    for (int i = 0; i < 1000; ++i) {
        std::string s(rng() % 50, 'a');
        for (char& c : s) c = char('a' + rng() % 26);
        check(s);
    }
    check<10, '0'>("090900080");
    check<256, 0>(std::string("\xff\0\xfe\0\xff", 5));
    int n = 200000;
    PalindromicTree<2> large(std::string(n, 'a'));
    auto freq = large.occurrences();
    assert(int(freq.size()) == n);
    for (int i = 0; i < n; ++i) assert(freq[i] == n - i);
    int id = large.push_back('b');
    assert(id == n && large.length(id) == 1 && large.suffix_link(id) == -1);
}
