#include "string/edit_distance.hpp"
#include "string/lcs.hpp"
#include "string/prefix_substring_lcs.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <random>
#include <utility>
#include <vector>

// 小さな表を丸ごと作り、帯制限・一行 DP・復元・区間問い合わせとは独立に照合。
template <class T>
std::pair<int, int> oracle(const std::vector<T>& s, const std::vector<T>& t) {
    int n = int(s.size()), m = int(t.size());
    std::vector edit(n + 1, std::vector<int>(m + 1)), lcs = edit;
    for (int i = 0; i <= n; ++i) edit[i][0] = i;
    for (int j = 0; j <= m; ++j) edit[0][j] = j;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            bool eq = s[i - 1] == t[j - 1];
            edit[i][j] = std::min({edit[i - 1][j] + 1, edit[i][j - 1] + 1, edit[i - 1][j - 1] + !eq});
            lcs[i][j] = std::max({lcs[i - 1][j], lcs[i][j - 1], lcs[i - 1][j - 1] + eq});
        }
    }
    return {edit[n][m], lcs[n][m]};
}

template <class T>
void check(const std::vector<T>& s, const std::vector<T>& t, bool all_queries = false) {
    int n = int(s.size()), m = int(t.size());
    auto [dist, len] = oracle(s, t);
    assert(edit_distance(s, t) == dist);
    for (int k : {-1, 0, dist - 1, dist, dist + 1, std::numeric_limits<int>::max()})
        assert(edit_distance_at_most(s, t, k) == (dist <= k));
    assert(lcs_length(s, t) == len);
    auto seq = longest_common_subsequence(s, t);
    assert(int(seq.size()) == len);
    for (const auto* a : {&s, &t}) {
        int p = 0;
        for (const auto& x : *a)
            if (p < len && x == seq[p]) ++p;
        assert(p == len);
    }
    std::vector<std::array<int, 3>> queries{{n, 0, m}, {0, 0, m}, {n, m, m}, {n, 0, m}};
    std::vector<int> answers{len, 0, 0, len};
    if (all_queries) {
        for (int a = 0; a <= n; ++a) {
            for (int l = 0; l <= m; ++l) {
                for (int r = l; r <= m; ++r) {
                    queries.push_back({a, l, r});
                    answers.push_back(oracle(std::vector<T>(s.begin(), s.begin() + a), std::vector<T>(t.begin() + l, t.begin() + r)).second);
                }
            }
        }
    }
    assert(prefix_substring_lcs(s, t, queries) == answers);
}

int main() {
    std::vector<std::vector<int>> words{{}};
    for (int n = 1; n <= 4; ++n) {
        for (int bits = 0; bits < 1 << n; ++bits) {
            std::vector<int> a(n);
            for (int i = 0; i < n; ++i) a[i] = bits >> i & 1 ? -7 : 249;
            words.push_back(a);
        }
    }
    for (const auto& a : words)
        for (const auto& b : words) check(a, b, true);

    check<bool>({true, false, true}, {false, true}, true);
    check<unsigned long>({~0UL, 0, 255, 256}, {0, ~0UL, 511}, true);
    std::mt19937 rng(887);
    constexpr long alphabet[] = {std::numeric_limits<long>::min(), -257, -1, 255, 0, 1L << 45, std::numeric_limits<long>::max()};
    for (int trial = 0; trial < 500; ++trial) {
        std::vector<long> a(rng() % 33), b(rng() % 33);
        for (auto& x : a) x = alphabet[rng() % 7];
        for (auto& x : b) x = alphabet[rng() % 7];
        check(a, b);
    }
    std::vector<long> s(200000, -1), t = s;
    t[12345] = 255;
    assert(edit_distance(s, t) == 1 && edit_distance_at_most(s, t, 1));
    assert(lcs_length(s, std::vector<long>{255, -1}) == 1);
    assert(longest_common_subsequence(s, std::vector<long>{255, -1}) == std::vector<long>{-1});
    assert(edit_distance("kitten", "sitting") == 3 && edit_distance_at_most("kitten", "sitting", 3));
    assert(lcs_length("abcde", "ace") == 3 && longest_common_subsequence("abcde", "ace") == "ace");
}
