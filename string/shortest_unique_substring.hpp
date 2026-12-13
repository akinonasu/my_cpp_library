#pragma once
#include <algorithm>
#include <string_view>
#include <vector>
#include "suffix_array.hpp"

// 各位置 i で始まり、s 全体で 1 回だけ現れる空でない部分文字列の最短長。なければ -1。
// 重なった出現も別に数える。任意のバイト列に対応し、空なら空配列。
// n = s.size() として n+1 は int に収まること。時間 O(n log(n+1))、追加空間 O(n)。
inline std::vector<int> shortest_unique_substring(std::string_view s) {
    int n = int(s.size());
    auto sa = suffix_array(s);
    auto lcp = lcp_array(s, sa);
    std::vector<int> ans(n, -1);
    for (int i = 0; i < n; ++i) {
        // 同じ接頭辞を持つ接尾辞は辞書順で連続するため、両隣だけ調べればよい。
        int h = i ? lcp[i - 1] : 0;
        if (i + 1 < n) h = std::max(h, lcp[i]);
        if (h < n - sa[i]) ans[sa[i]] = h + 1;
    }
    return ans;
}
