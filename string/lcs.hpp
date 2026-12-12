#pragma once
#include <algorithm>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace internal {

// t の各接頭辞との LCS 長を 1 行で求める。backward なら両方を末尾から読む。
inline std::vector<int> lcs_row(std::string_view s, std::string_view t, bool backward) {
    int n = int(s.size()), m = int(t.size());
    std::vector<int> dp(m + 1);
    for (int i = 0; i < n; ++i) {
        char a = s[backward ? n - 1 - i : i];
        int diag = 0;
        for (int j = 1; j <= m; ++j) {
            int old = dp[j];
            char b = t[backward ? m - j : j - 1];
            dp[j] = a == b ? diag + 1 : std::max(dp[j], dp[j - 1]);
            diag = old;
        }
    }
    return dp;
}

// Hirschberg 法。s の中央で分けたときの、左右の LCS 長の和を最大にする t の分割点を探す。
inline void lcs_restore(std::string_view s, std::string_view t, std::string& ans) {
    if (s.empty() || t.empty()) return;
    if (s.size() == 1) {
        if (t.find(s[0]) != std::string_view::npos) ans += s[0];
        return;
    }
    int mid = int(s.size()) / 2, m = int(t.size()), split = 0;
    {
        auto left = lcs_row(s.substr(0, mid), t, false);
        auto right = lcs_row(s.substr(mid), t, true);
        for (int j = 1; j <= m; ++j) {
            if (left[j] + right[m - j] > left[split] + right[m - split]) split = j;
        }
    }
    lcs_restore(s.substr(0, mid), t.substr(0, split), ans);
    lcs_restore(s.substr(mid), t.substr(split), ans);
}

}  // namespace internal

// 長さ n, m の文字列の最長共通部分列の長さ。連続でなくてよい。片方が空なら 0。
// 時間 O(nm)、追加空間 O(min(n,m))。
inline int lcs_length(std::string_view s, std::string_view t) {
    if (s.size() < t.size()) std::swap(s, t);
    if (t.empty()) return 0;
    return internal::lcs_row(s, t, false).back();
}

// 最長共通部分列を 1 つ復元する。共通の文字がなければ空文字列。
// 時間 O(nm)、再帰を含む追加空間 O(min(n,m) + log(n+m+1))。
inline std::string longest_common_subsequence(std::string_view s, std::string_view t) {
    if (s.size() < t.size()) std::swap(s, t);
    std::string ans;
    internal::lcs_restore(s, t, ans);
    return ans;
}
