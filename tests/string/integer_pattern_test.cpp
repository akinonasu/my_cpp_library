#include "string/kmp.hpp"
#include "string/string_isomorphism.hpp"
#include "string/subsequence.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <set>
#include <string_view>
#include <vector>

struct Token {
    int value;
    bool operator==(const Token&) const = default;
};

// 小さい列では全ての接頭辞・周期・部分列を実際に列挙する。
int main() {
    std::vector<std::vector<int>> all{{}};
    for (int n = 1, begin = 0; n <= 6; ++n) {
        int end = int(all.size());
        for (int i = begin; i < end; ++i) {
            for (int x : {INT_MIN, 1000, INT_MAX}) {
                auto v = all[i];
                v.push_back(x);
                all.push_back(v);
            }
        }
        begin = end;
    }
    for (const auto& a : all) {
        int n = int(a.size());
        std::vector<int> pi(n), labels;
        std::vector<int> seen;
        for (int i = 0; i < n; ++i) {
            for (int k = 1; k <= i; ++k)
                if (std::equal(a.begin(), a.begin() + k, a.begin() + i + 1 - k)) pi[i] = k;
            auto it = std::find(seen.begin(), seen.end(), a[i]);
            labels.push_back(int(it - seen.begin()));
            if (it == seen.end()) seen.push_back(a[i]);
        }
        assert(prefix_function(a) == pi);
        assert(string_pattern(a) == labels);
        int p = n ? 1 : 0;
        while (p < n && !std::equal(a.begin() + p, a.end(), a.begin())) ++p;
        assert(minimum_period(a) == p);

        std::set<std::vector<int>> subsequences;
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::vector<int> v;
            for (int i = 0; i < n; ++i)
                if ((mask >> i) & 1) v.push_back(a[i]);
            subsequences.insert(v);
        }
        for (const auto& b : all) {
            assert(is_subsequence(b, a) == subsequences.contains(b));
            bool iso = a.size() == b.size();
            for (int i = 0; iso && i < n; ++i)
                for (int j = 0; j < i; ++j)
                    if ((a[i] == a[j]) != (b[i] == b[j])) iso = false;
            assert(is_string_isomorphic(a, b) == iso);
        }
    }

    const std::vector<long> cycle{LONG_MAX, LONG_MIN, LONG_MAX, LONG_MIN, LONG_MAX};
    assert(minimum_period(cycle) == 2);
    assert(string_pattern(cycle) == string_pattern(std::string_view("\0\xff\0\xff\0", 5)));
    assert(is_string_isomorphic(cycle, std::vector<bool>{0, 1, 0, 1, 0}));
    assert(!is_string_isomorphic(cycle, std::vector<bool>{1, 1, 1, 1, 1}));
    const std::vector<Token> t{{1}, {2}, {1}};
    assert((prefix_function(t) == std::vector{0, 0, 1}) && minimum_period(t) == 2);
    assert(is_subsequence(std::vector<Token>{{1}, {1}}, t));
    assert((string_pattern("babb") == std::vector{0, 1, 0, 0}));
    assert(is_string_isomorphic("babb", "xyxx"));
    assert(is_subsequence("aa", "aba") && !is_subsequence("aba", "aab"));
    assert(prefix_function({}).empty() && minimum_period({}) == 0);

    std::vector<long> many(200000, LONG_MIN);
    assert(minimum_period(many) == 1);
    many.back() = LONG_MAX;
    assert(minimum_period(many) == int(many.size()));
    assert(is_subsequence(std::vector<long>{LONG_MIN, LONG_MAX}, many));
    assert(string_pattern(many).back() == 1);
}
