#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

// 選び方の個数と、各選び方での部分和を足し合わせた値。
struct SubsetSumStats {
    long count = 0;
    __int128_t sum = 0;
};

// 和が limit 未満の部分集合を半分全列挙で集計する。戻り値の [k] がちょうど k 個選ぶ場合 (0 <= k <= n)。
// 負数可。同じ値でも添字で区別し、空集合の和は 0。n <= 60（数値上の上限。実用上は 40 程度）。
// m = ceil(n/2) として時間 O((n + 1) 2^m)、追加空間 O(2^m)。
inline std::vector<SubsetSumStats> subset_sum_less_by_size(const std::vector<long>& a, __int128_t limit) {
    assert(a.size() <= 60);
    int n = int(a.size());
    auto enumerate = [&](int l, int r) {
        std::vector<std::vector<__int128_t>> sums(r - l + 1);
        sums[0].push_back(0);
        for (int i = l; i < r; ++i) {
            for (int k = i - l; k >= 0; --k) {
                for (auto s : sums[k]) sums[k + 1].push_back(s + a[i]);
            }
        }
        for (auto& v : sums) std::sort(v.begin(), v.end());
        return sums;
    };

    auto left = enumerate(0, n / 2);
    auto right = enumerate(n / 2, n);
    std::vector<SubsetSumStats> ans(n + 1);
    for (int i = 0; i < int(left.size()); ++i) {
        for (int j = 0; j < int(right.size()); ++j) {
            // 左の和を大きい順に見ると、組み合わせられる右の和は先頭から単調に増える。
            int count = 0;
            __int128_t sum = 0;
            for (int p = int(left[i].size()) - 1; p >= 0; --p) {
                auto x = left[i][p];
                while (count < int(right[j].size()) && x + right[j][count] < limit) {
                    sum += right[j][count++];
                }
                ans[i + j].count += count;
                ans[i + j].sum += x * count + sum;
            }
        }
    }
    return ans;
}
