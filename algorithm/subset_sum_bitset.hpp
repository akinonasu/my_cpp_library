#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

namespace internal {

// 部分和 s を作れるとき、s / 64 番目のワードの下から s % 64 ビット目を立てる。
template <class T>
std::vector<std::uint64_t> subset_sum_words(const std::vector<T>& a, int limit, std::vector<int>* last) {
    std::vector<std::uint64_t> dp(limit / 64 + 1);
    dp[0] = 1;
    int hi = 0;
    for (int i = 0; i < int(a.size()); ++i) {
        assert(a[i] >= 0);
        if (a[i] == 0 || std::uint64_t(a[i]) > std::uint64_t(limit)) continue;
        int x = int(a[i]), q = x / 64, r = x % 64;
        hi = int(std::min<long>(limit, long(hi) + x));
        // 大きい和から更新し、同じ要素を 2 回使わない。
        for (int j = hi / 64; j >= q; --j) {
            auto bits = dp[j - q] << r;
            if (r && j > q) bits |= dp[j - q - 1] >> (64 - r);
            if (last) {
                // 初めて作れた和だけ記録すれば、復元時の添字は必ず減少する。
                for (auto added = bits & ~dp[j]; added; added &= added - 1) {
                    int s = j * 64 + std::countr_zero(added);
                    if (s <= limit) (*last)[s] = i;
                }
            }
            dp[j] |= bits;
        }
    }
    return dp;
}

} // namespace internal

// 各要素を高々 1 回選んで和 s を作れるかを s = 0, ..., limit の順に返す。空集合の和は 0。
// a は 64 bit 以下の非負整数列、n = a.size() は int に収まり、limit >= 0。
// W = floor(limit / 64) + 1 として時間 O(nW + limit + 1)、空間 O(W) ワード。
template <class T = int>
std::vector<bool> subset_sum_bitset(const std::vector<T>& a, int limit) {
    assert(limit >= 0);
    auto dp = internal::subset_sum_words(a, limit, nullptr);
    std::vector<bool> ans(long(limit) + 1);
    for (long s = 0; s <= limit; ++s) ans[s] = (dp[s / 64] >> (s % 64)) & 1;
    return ans;
}

// 同じ条件で和 target を作る添字列を昇順で 1 つ返す。0 なら {true, {}}、不可能なら {false, {}}。
// limit = target として時間は上と同じ、空間 O(target + 1)。
template <class T = int>
std::pair<bool, std::vector<int>> subset_sum_restore(const std::vector<T>& a, int target) {
    assert(target >= 0);
    if (target == 0) return {true, {}};
    std::vector<int> last(long(target) + 1, -1);
    internal::subset_sum_words(a, target, &last);
    if (last[target] == -1) return {false, {}};
    std::vector<int> ids;
    for (int s = target; s > 0; s -= int(a[last[s]])) ids.push_back(last[s]);
    std::reverse(ids.begin(), ids.end());
    return {true, std::move(ids)};
}
