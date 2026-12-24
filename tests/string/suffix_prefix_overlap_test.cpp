#include "string/kmp.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <string>
#include <string_view>
#include <vector>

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

int brute_overlap(const std::vector<int>& left, const std::vector<int>& right) {
    int n = int(left.size()), k = std::min(n, int(right.size()));
    for (; k > 0; --k) {
        bool same = true;
        for (int j = 0; j < k; ++j) {
            if (left[n - k + j] != right[j]) same = false;
        }
        if (same) return k;
    }
    return 0;
}

struct Token {
    int value = 0;
    inline static int comparisons = 0;
    bool operator==(const Token& other) const {
        ++comparisons;
        return value == other.value;
    }
    bool operator!=(const Token&) const = delete;
};

int main() {
    auto all = sequences(5);
    for (const auto& a : all) {
        for (const auto& b : all) assert(suffix_prefix_overlap(a, b) == brute_overlap(a, b));
    }
    assert(suffix_prefix_overlap("", "") == 0);
    assert(suffix_prefix_overlap("ab", "") == 0 && suffix_prefix_overlap("", "ab") == 0);
    assert(suffix_prefix_overlap("abc", "bcd") == 2);
    assert(suffix_prefix_overlap("bcd", "abc") == 0);
    assert(suffix_prefix_overlap("aba", "aba") == 3);
    assert(suffix_prefix_overlap("abababa", "ababa") == 5);
    assert(suffix_prefix_overlap(std::string("xy##"), std::string_view("##abc")) == 2);
    assert(suffix_prefix_overlap(std::string_view("x\0a", 3), std::string_view("\0ab", 3)) == 2);
    assert(suffix_prefix_overlap(std::vector<Token>{{1}, {2}}, std::vector<Token>{{2}, {3}}) == 1);
    assert(suffix_prefix_overlap(std::vector<bool>{true, false, true}, std::vector<bool>{false, true}) == 2);

    std::mt19937 rng(3431200);
    for (int test = 0; test < 2000; ++test) {
        int n = rng() % 80, m = rng() % 80;
        std::vector<int> a(n), b(m);
        int alphabet = rng() % 5 + 1;
        for (int& x : a) x = rng() % alphabet;
        for (int& x : b) x = rng() % alphabet;
        if (test % 2 == 0) {
            int k = rng() % (std::min(n, m) + 1);
            for (int j = 0; j < k; ++j) b[j] = a[n - k + j];
        }
        assert(suffix_prefix_overlap(a, b) == brute_overlap(a, b));
    }

    // 極端に長さが異なる場合にも、短い列の長さに比例する比較回数だけ。
    std::vector<Token> big(1000000), small(7);
    Token::comparisons = 0;
    assert(suffix_prefix_overlap(big, small) == 7);
    assert(Token::comparisons <= 6 * int(small.size()));
    Token::comparisons = 0;
    assert(suffix_prefix_overlap(small, big) == 7);
    assert(Token::comparisons <= 6 * int(small.size()));

    std::string a(1000000, 'a'), b(500000, 'a');
    assert(suffix_prefix_overlap(a, b) == int(b.size()));
    a.back() = 'b';
    assert(suffix_prefix_overlap(a, b) == 0);
}
