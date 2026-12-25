#include "string/suffix_array.hpp"
#include "string/lyndon_factorization.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <set>
#include <string>
#include <utility>
#include <vector>

using Seq = std::vector<long>;

// 各接尾辞・全区間を実際に切り出す小規模用オラクル。
void check(const Seq& a, const std::vector<Seq>& patterns) {
    int n = int(a.size());
    std::vector<int> expected(n);
    std::iota(expected.begin(), expected.end(), 0);
    std::sort(expected.begin(), expected.end(), [&](int i, int j) {
        return std::lexicographical_compare(a.begin() + i, a.end(), a.begin() + j, a.end());
    });
    auto sa = suffix_array(a);
    assert(sa == expected);
    auto lcp = lcp_array(a, sa);
    assert(int(lcp.size()) == std::max(0, n - 1));
    for (int i = 0; i + 1 < n; ++i) {
        int j = sa[i], k = sa[i + 1];
        auto m = std::mismatch(a.begin() + j, a.end(), a.begin() + k, a.end());
        assert(lcp[i] == m.first - (a.begin() + j));
    }
    std::set<Seq> subs;
    for (int l = 0; l < n; ++l)
        for (int r = l + 1; r <= n; ++r) subs.emplace(a.begin() + l, a.begin() + r);
    assert(count_distinct_substrings(a) == long(subs.size()));
    for (const auto& p : patterns) {
        int less = 0, equal = 0;
        for (int i : sa) {
            Seq prefix(a.begin() + i, a.begin() + std::min(n, i + int(p.size())));
            less += prefix < p;
            equal += prefix == p;
        }
        assert(suffix_array_range(a, sa, p) == std::pair(less, less + equal));

        int best = 0;
        for (int l = 0; l < int(p.size()); ++l)
            for (int r = l + best + 1; r <= int(p.size()); ++r)
                if (subs.contains(Seq(p.begin() + l, p.begin() + r))) best = r - l;
        auto common = longest_common_substring(a, p);
        assert(int(common.size()) == best);
        if (best) {
            assert(subs.contains(common));
            assert(std::search(p.begin(), p.end(), common.begin(), common.end()) != p.end());
        }
    }

    // 分解が列全体を覆い、各因子がすべての真の接尾辞より小さく、広義単調減少なら一意。
    int pos = 0;
    Seq previous;
    for (auto [l, r] : lyndon_factorization(a)) {
        assert(l == pos && l < r && r <= n);
        Seq word(a.begin() + l, a.begin() + r);
        for (int j = l + 1; j < r; ++j) assert(word < Seq(a.begin() + j, a.begin() + r));
        assert(!l || word <= previous);
        previous = word;
        pos = r;
    }
    assert(pos == n);
}

std::vector<Seq> all_sequences(int depth) {
    std::vector<Seq> level(1), all(1);
    while (depth--) {
        std::vector<Seq> next;
        for (auto a : level) {
            a.push_back(0);
            for (long x : {std::numeric_limits<long>::min(), -3L, std::numeric_limits<long>::max()}) {
                a.back() = x;
                next.push_back(a);
            }
        }
        all.insert(all.end(), next.begin(), next.end());
        level.swap(next);
    }
    return all;
}

int main() {
    auto patterns = all_sequences(3);
    for (const Seq& a : all_sequences(5)) check(a, patterns);
    check({0, 300, 1L << 40, -1, 300, 0}, {{}, {300}, {300, 0}, {300, 0, -1}, {150}});
    // 1 バイトを超える種類数と、long の端点を含む。全要素が異なると区間数は 32 bit を超える。
    int n = 100000;
    Seq a(n);
    std::iota(a.begin(), a.end(), std::numeric_limits<long>::min());
    auto sa = suffix_array(a);
    for (int i = 0; i < n; ++i) assert(sa[i] == i);
    assert(count_distinct_substrings(a) == long(n) * (n + 1) / 2);
    assert((lyndon_factorization(a) == std::vector{std::pair(0, n)}));
    assert(longest_common_substring(a, a) == a);

    // 文字列リテラルは引き続き文字列API。0 や上位ビットの立った文字も符号なしバイト順。
    std::string s("\xff\0\x80\xff", 4);
    Seq bytes{255, 0, 128, 255};
    assert(suffix_array(s) == suffix_array(bytes));
    assert(lyndon_factorization(s) == lyndon_factorization(bytes));
    assert(count_distinct_substrings("aba") == 5);
    assert(longest_common_substring("aba", "bac") == "ba");
    std::vector<int> ints{-3, 256, -3};
    assert((suffix_array(ints) == std::vector<int>{2, 0, 1}));
}
