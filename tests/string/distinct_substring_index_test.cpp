#include "string/suffix/distinct_substring_index.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

void check(const std::string& s) {
    int n = int(s.size());
    std::set<std::string> words;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j <= n; ++j) words.insert(s.substr(i, j - i));
    }
    DistinctSubstringIndex index(s);
    assert(index.size() == long(words.size()));
    std::vector<int> count(n + 1);
    long k = 0;
    for (const auto& w : words) {
        auto [l, r] = index.kth(k++);
        assert(0 <= l && l < r && r <= n && s.substr(l, r - l) == w);
        ++count[w.size()];
    }
    assert(index.count_by_length() == count);
    for (long bad : {std::numeric_limits<long>::min(), -1L, k, std::numeric_limits<long>::max()})
        assert(index.kth(bad) == std::make_pair(-1, -1));
}

int main() {
    check("");
    check("a");
    check("aaaaa");
    check("banana");
    DistinctSubstringIndex("aba").dump();
    std::mt19937 rng(20261213);
    for (int t = 0; t < 2000; ++t) {
        std::string s(rng() % 22, 'a');
        int sigma = t % 2 ? 256 : 3;
        for (char& c : s) c = char(rng() % sigma);
        check(s);
    }
    // 接尾辞の順位は int でも、異なる部分文字列の個数は int を超える。
    std::string s(100000, 'a');
    for (char& c : s) c = char(rng() % 256);
    DistinctSubstringIndex index(s);
    assert(index.size() > std::numeric_limits<int>::max());
    long total = 0;
    for (int x : index.count_by_length()) total += x;
    assert(total == index.size());
    assert(index.kth(total - 1).second == int(s.size()));
}
