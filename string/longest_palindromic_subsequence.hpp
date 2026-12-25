#pragma once
#include <string_view>
#include <vector>

namespace internal {

template <class Seq>
std::vector<int> longest_palindromic_subsequence_indices(const Seq& s) {
    int n = int(s.size());
    if (!n) return {};
    std::vector<int> dp(n, 1);
    std::vector<bool> skip_left(long(n) * (n - 1) / 2);
    auto id = [n](int i, int j) { return long(i) * (2L * n - i - 1) / 2 + j - i - 1; };
    for (int i = n - 2; i >= 0; --i) {
        int inner = 0;
        for (int j = i + 1; j < n; ++j) {
            // [i, j] の両端が等しければ両方を採用し、異なれば片方を捨てる。
            int old = dp[j];
            if (s[i] == s[j])
                dp[j] = inner + 2;
            else if (old > dp[j - 1])
                skip_left[id(i, j)] = true;
            else
                dp[j] = dp[j - 1];
            inner = old;
        }
    }
    std::vector<int> ans(dp.back());
    int l = 0, r = int(ans.size());
    for (int i = 0, j = n - 1; i <= j;) {
        if (i == j) {
            ans[l] = i;
            break;
        }
        if (s[i] == s[j]) {
            ans[l++] = i++;
            ans[--r] = j--;
        } else if (skip_left[id(i, j)])
            ++i;
        else
            --j;
    }
    return ans;
}

}  // namespace internal

// 最長の回文部分列を 1 つ、元の添字の昇順列で返す。連続でなくてよい。空なら空配列。
// n = s.size() は int に収まること。時間 O(n²)、追加空間 O(n²)。
// 長さの DP は 1 行だけ持ち、復元用に n(n-1)/2 ビットを使う。
inline std::vector<int> longest_palindromic_subsequence(std::string_view s) {
    return internal::longest_palindromic_subsequence_indices(s);
}

// 配列版。要素は == で比較し、座標圧縮は不要。
template <class T>
std::vector<int> longest_palindromic_subsequence(const std::vector<T>& a) {
    return internal::longest_palindromic_subsequence_indices(a);
}
