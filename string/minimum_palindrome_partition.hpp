#pragma once
#include <algorithm>
#include <string_view>
#include <utility>
#include <vector>
#include "palindromic_tree.hpp"

// s を最少個の空でない回文に分割し、各区間 [l, r) を左から順に返す。空文字列なら空配列。
// 文字は Base から連続する Sigma 種類（既定は英小文字）。n = |s|、n+2 は int に収まること。
// 異なる回文の数を D として時間 O(n log(n+1)+(D+2)×Sigma)、空間 O(n+(D+2)×Sigma)。
template <int Sigma = 26, char Base = 'a'>
std::vector<std::pair<int, int>> minimum_palindrome_partition(std::string_view s) {
    int n = int(s.size());
    PalindromicTree<Sigma, Base> tree;
    auto length = [&](int v) { return v == -1 ? 0 : tree.length(v); };
    // 接尾辞リンクで長さの差が等しい回文をまとめ、次の組へ link で飛ぶ。
    struct Series {
        int diff, link, start;
    };
    std::vector<Series> series;
    std::vector<int> dp(n + 1), prev(n + 1);
    for (int r = 1; r <= n; ++r) {
        int last = tree.push_back(s[r - 1]);
        if (last == int(series.size())) {
            int p = tree.suffix_link(last);
            int d = length(last) - length(p);
            int link = p != -1 && series[p].diff == d ? series[p].link : p;
            series.push_back({d, link, 0});
        }
        dp[r] = r + 1;
        for (int v = last; v != -1; v = series[v].link) {
            auto& [diff, link, start] = series[v];
            // 組内の最短の回文を試す。残りは右端 r-diff の同じ組を diff 文字伸ばしたもの。
            start = r - length(link) - diff;
            int p = tree.suffix_link(v);
            if (p != link && dp[series[p].start] < dp[start]) start = series[p].start;
            if (dp[start] + 1 < dp[r]) {
                dp[r] = dp[start] + 1;
                prev[r] = start;
            }
        }
    }
    std::vector<std::pair<int, int>> ans;
    for (int r = n; r > 0; r = prev[r]) ans.emplace_back(prev[r], r);
    std::reverse(ans.begin(), ans.end());
    return ans;
}
