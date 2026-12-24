#include "string/kmp.hpp"

#include <cassert>
#include <random>
#include <string>
#include <string_view>
#include <vector>

struct Token {
    int id;
    bool operator==(const Token&) const = default;
    bool operator!=(const Token&) const = delete;
};

std::vector<std::vector<int>> sequences(int max_length) {
    std::vector<std::vector<int>> all{{}};
    for (int begin = 0, len = 0; len < max_length; ++len) {
        int end = int(all.size());
        for (int i = begin; i < end; ++i) {
            for (int x : {-7, 0, 8}) {
                auto v = all[i];
                v.push_back(x);
                all.push_back(v);
            }
        }
        begin = end;
    }
    return all;
}

std::vector<int> brute_cyclic(const std::vector<int>& period, const std::vector<int>& pattern) {
    int n = int(period.size()), m = int(pattern.size());
    std::vector<int> ans;
    for (int i = 0; i < n; ++i) {
        int j = 0;
        while (j < m && period[(i + j) % n] == pattern[j]) ++j;
        if (j == m) ans.push_back(i);
    }
    return ans;
}

int main() {
    auto periods = sequences(6), patterns = sequences(4);
    for (const auto& period : periods) {
        for (const auto& pattern : patterns) {
            assert(cyclic_match_positions(period, pattern) == brute_cyclic(period, pattern));
        }
    }

    assert(cyclic_match_positions({}, {}).empty());
    assert(cyclic_match_positions({}, "ab").empty());
    assert((cyclic_match_positions("ab", {}) == std::vector{0, 1}));
    assert((cyclic_match_positions("ab", "ba") == std::vector{1}));
    assert((cyclic_match_positions("ab", "ababa") == std::vector{0}));
    assert((cyclic_match_positions("ab", "bababa") == std::vector{1}));
    assert((cyclic_match_positions("aaaa", "aa") == std::vector{0, 1, 2, 3}));
    assert((cyclic_match_positions("a", "aaaa") == std::vector{0}));
    assert(cyclic_match_positions("a", "b").empty());
    assert(cyclic_match_positions("ab", "ababc").empty());
    assert((cyclic_match_positions(std::string_view("a\0", 2), std::string_view("\0a\0", 3)) == std::vector{1}));
    assert((cyclic_match_positions(std::vector<Token>{{1}, {2}}, std::vector<Token>{{2}, {1}, {2}}) == std::vector{1}));
    assert((cyclic_match_positions(std::vector<bool>{true, false}, std::vector<bool>{false, true, false}) == std::vector{1}));

    std::mt19937 rng(135150430);
    for (int test = 0; test < 2000; ++test) {
        int n = rng() % 40 + 1, m = rng() % 150;
        std::vector<int> period(n), pattern(m);
        int alphabet = rng() % 5 + 1;
        for (auto& x : period) x = int(rng() % alphabet) - 2;
        int start = rng() % n;
        for (int j = 0; j < m; ++j) {
            pattern[j] = test % 2 == 0 ? period[(start + j) % n] : int(rng() % alphabet) - 2;
        }
        if (test % 5 == 0 && m) ++pattern[rng() % m];
        assert(cyclic_match_positions(period, pattern) == brute_cyclic(period, pattern));
    }

    // 長い周期列を実体化しなくても、複数周の一致を列挙できる。
    std::string period(500000, 'a'), pattern(1000000, 'a');
    auto all = cyclic_match_positions(period, pattern);
    assert(all.size() == period.size());
    for (int i = 0; i < int(all.size()); ++i) assert(all[i] == i);
    pattern.back() = 'b';
    assert(cyclic_match_positions(period, pattern).empty());
}
