#include "string/kmp.hpp"

#include <algorithm>
#include <bit>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::string> words(n);
    for (auto& s : words) std::cin >> s;

    // 長い順に残す。すでに採用した語に含まれる語は、同じ語も含めて不要。
    std::sort(words.begin(), words.end(), [](const auto& a, const auto& b) { return a.size() > b.size(); });
    std::vector<std::string> s;
    for (const auto& word : words) {
        bool found = false;
        for (const auto& t : s) {
            if (!kmp_search(t, word).empty()) {
                found = true;
                break;
            }
        }
        if (!found) s.push_back(word);
    }

    n = int(s.size());
    std::vector<std::vector<int>> cost(n, std::vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            // 末尾が s[i] のとき、s[j] の接頭辞と重なる分は追加しない。
            int overlap = prefix_function(s[j] + '#' + s[i]).back();
            cost[i][j] = int(s[j].size()) - overlap;
        }
    }

    // dp[mask, i] は mask 内の語を並べ、最後の語が i になる最短長。
    int full = (1 << n) - 1;
    std::vector<int> dp((full + 1) * n, 1'000'000'000);
    for (int i = 0; i < n; ++i) dp[(1 << i) * n + i] = int(s[i].size());
    for (int mask = 1; mask < full; ++mask) {
        for (int last = mask; last; last &= last - 1) {
            int i = std::countr_zero(unsigned(last));
            for (int rest = full ^ mask; rest; rest &= rest - 1) {
                int j = std::countr_zero(unsigned(rest));
                int& next = dp[(mask | (1 << j)) * n + j];
                next = std::min(next, dp[mask * n + i] + cost[i][j]);
            }
        }
    }
    std::cout << *std::min_element(dp.begin() + full * n, dp.end()) << '\n';
}
