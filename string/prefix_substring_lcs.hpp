#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <numeric>
#include <string_view>
#include <utility>
#include <vector>
#include "../data_structure/fenwick_tree.hpp"

namespace internal {
template <class Seq>
std::vector<int> prefix_substring_lcs_impl(const Seq& s, const Seq& t, const std::vector<std::array<int, 3>>& queries) {
    int m = int(s.size()), n = int(t.size()), q = int(queries.size());
    std::vector<int> ans(q);
    std::vector<std::vector<int>> by_prefix(m + 1);
    int limit = 0;
    for (int i = 0; i < q; ++i) {
        auto [a, l, r] = queries[i];
        assert(0 <= a && a <= m && 0 <= l && l <= r && r <= n);
        if (a == 0 || l == r) continue;
        by_prefix[a].push_back(i);
        limit = std::max(limit, a);
    }
    if (limit == 0) return ans;

    // 半局所 LCS。左端 l <= j に対し、t[j] を末尾に加えると長さが 1 増える条件は border[j] < l。
    std::vector<int> border(n), next(q);
    std::iota(border.begin(), border.end(), 0);
    for (int a = 1; a <= limit; ++a) {
        // s[a-1] の追加で t[l,j) との LCS が伸びる条件は carry >= l。
        // 一致なら 2 つの境界を交換し、不一致なら通常の DP の max に従って小さい方を右へ渡す。
        int carry = -1;
        for (int j = 0; j < n; ++j) {
            if (s[a - 1] == t[j] || carry > border[j]) std::swap(carry, border[j]);
        }
        if (by_prefix[a].empty()) continue;

        // 右端順に border[j]+1 を数える。j < l なら必ず border[j] <= j < l なので l 個除く。
        std::vector<int> head(n, -1);
        for (int i : by_prefix[a]) {
            int j = queries[i][2] - 1;
            next[i] = head[j];
            head[j] = i;
        }
        FenwickTree<int> bit(n + 1);
        for (int j = 0; j < n; ++j) {
            bit.add(border[j] + 1, 1);
            for (int i = head[j]; i != -1; i = next[i]) {
                int l = queries[i][1];
                ans[i] = bit.sum(l + 1) - l;
            }
        }
    }
    return ans;
}
}  // namespace internal

// 各 {a, l, r} について s[0,a) と t[l,r) の最長共通部分列の長さを入力順に返す。片方が空なら 0。
// m = |s|, n = |t|, q = クエリ数。0 <= a <= m, 0 <= l <= r <= n。m+1, n+1, q は int に収まること。
// 時間 O(m+n+(mn+q) log(n+2))、追加空間 O(m+n+q)。全クエリを先に与える。
inline std::vector<int> prefix_substring_lcs(std::string_view s, std::string_view t, const std::vector<std::array<int, 3>>& queries) {
    return internal::prefix_substring_lcs_impl(s, t, queries);
}

// 等値比較できる要素列版。同じ {a,l,r} と計算量で、圧縮は不要。
template <class T>
std::vector<int> prefix_substring_lcs(const std::vector<T>& s, const std::vector<T>& t, const std::vector<std::array<int, 3>>& queries) {
    return internal::prefix_substring_lcs_impl(s, t, queries);
}
