#pragma once
#include <algorithm>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace internal {

// t の各接頭辞との LCS 長を 1 行で求める。backward なら両方を末尾から読む。
template <class It>
std::vector<int> lcs_row(It s, int n, It t, int m, bool backward) {
    std::vector<int> dp(m + 1);
    for (int i = 0; i < n; ++i) {
        const auto& a = s[backward ? n - 1 - i : i];
        int diag = 0;
        for (int j = 1; j <= m; ++j) {
            int old = dp[j];
            const auto& b = t[backward ? m - j : j - 1];
            dp[j] = a == b ? diag + 1 : std::max(dp[j], dp[j - 1]);
            diag = old;
        }
    }
    return dp;
}

// Hirschberg 法。s の中央で分けたときの、左右の LCS 長の和を最大にする t の分割点を探す。
template <class It, class Result>
void lcs_restore(It s, int n, It t, int m, Result& ans) {
    if (n == 0 || m == 0) return;
    if (n == 1) {
        if (std::find(t, t + m, s[0]) != t + m) ans.push_back(s[0]);
        return;
    }
    int mid = n / 2, split = 0;
    {
        auto left = lcs_row(s, mid, t, m, false);
        auto right = lcs_row(s + mid, n - mid, t, m, true);
        for (int j = 1; j <= m; ++j) {
            if (left[j] + right[m - j] > left[split] + right[m - split]) split = j;
        }
    }
    lcs_restore(s, mid, t, split, ans);
    lcs_restore(s + mid, n - mid, t + split, m - split, ans);
}

}  // namespace internal

// 長さ n, m の文字列の最長共通部分列の長さ。連続でなくてよい。片方が空なら 0。各長さ + 1 は int に収まること。
// 時間 O(nm)、追加空間 O(min(n,m))。
inline int lcs_length(std::string_view s, std::string_view t) {
    if (s.size() < t.size()) std::swap(s, t);
    if (t.empty()) return 0;
    return internal::lcs_row(s.begin(), int(s.size()), t.begin(), int(t.size()), false).back();
}

// 最長共通部分列を 1 つ復元する。共通の文字がなければ空文字列。
// 時間 O(nm)、再帰を含む追加空間 O(min(n,m) + log(n+m+1))。
inline std::string longest_common_subsequence(std::string_view s, std::string_view t) {
    if (s.size() < t.size()) std::swap(s, t);
    std::string ans;
    internal::lcs_restore(s.begin(), int(s.size()), t.begin(), int(t.size()), ans);
    return ans;
}

// 等値比較できる要素列の LCS 長。文字列版と同じ時間・空間で、値の圧縮は不要。
template <class T>
int lcs_length(const std::vector<T>& s, const std::vector<T>& t) {
    if (s.size() < t.size()) return lcs_length(t, s);
    if (t.empty()) return 0;
    return internal::lcs_row(s.begin(), int(s.size()), t.begin(), int(t.size()), false).back();
}

// 最長共通部分列を元の要素型で 1 つ返す。同率ならどれを返すかは保証しない。
template <class T>
std::vector<T> longest_common_subsequence(const std::vector<T>& s, const std::vector<T>& t) {
    if (s.size() < t.size()) return longest_common_subsequence(t, s);
    std::vector<T> ans;
    internal::lcs_restore(s.begin(), int(s.size()), t.begin(), int(t.size()), ans);
    return ans;
}
