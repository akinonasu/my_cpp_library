#include "string/kmp.hpp"

#include <cassert>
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

int main() {
    auto texts = sequences(6), patterns = sequences(4);
    for (const auto& text : texts) {
        for (const auto& pattern : patterns) {
            std::vector<int> want;
            int n = int(text.size()), m = int(pattern.size());
            for (int l = 0; l + m <= n; ++l) {
                int j = 0;
                while (j < m && text[l + j] == pattern[j]) ++j;
                if (j == m) want.push_back(l);
            }
            assert(kmp_search(text, pattern) == want);
        }
    }

    assert((kmp_search("ababa", "aba") == std::vector{0, 2}));
    assert((kmp_search(std::string("aaaa"), "aa") == std::vector{0, 1, 2}));
    assert((kmp_search(std::string_view("ab\0ab", 5), "ab") == std::vector{0, 3}));
    assert((kmp_search("ab", {}) == std::vector{0, 1, 2}));
    assert((kmp_search({}, {}) == std::vector{0}));
    assert((kmp_search(std::vector<int>{1}, {}) == std::vector{0, 1}));
    assert((prefix_function("ababa") == std::vector{0, 0, 1, 2, 3}));
    assert(minimum_period("ababa") == 2 && minimum_period("") == 0);
    assert((kmp_search(std::vector<Token>{{1}, {2}, {1}, {2}}, std::vector<Token>{{1}, {2}}) == std::vector{0, 2}));
    assert((kmp_search(std::vector<bool>{true, true, true}, std::vector<bool>{true, true}) == std::vector{0, 1}));
}
