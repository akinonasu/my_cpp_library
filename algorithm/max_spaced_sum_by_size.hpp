#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <vector>
#include "../math/convolution/min_plus_convolution.hpp"

// 添字の差がどの 2 個でも gap 以上になるよう、ちょうど k 個選ぶ最大和を k = 0..m の順に返す。
// gap >= 1、n = weights.size() と n+1 は int、実現可能な各選択の和の絶対値は long に収まること。
// 負数可。空列なら {0}。m = ceil(n/gap) として時間 O(n gap² log(m+1))、追加空間 O(n gap)。
inline std::vector<long> max_spaced_sum_by_size(const std::vector<long>& weights, int gap) {
    assert(gap >= 1);
    int n = int(weights.size());
    if (n == 0) return {0};
    int m = (n - 1) / gap + 1;

    // 選べる個数が少なければ、各接頭辞での最大和を個数ごとに更新する。時間 O(nm)、空間 O(n)。
    if (m <= long(gap) * gap) {
        std::vector<long> prev(n), cur(n), ans{0};
        for (int k = 0; k < m; ++k) {
            for (int i = k * gap; i < n; ++i) {
                long take = weights[i] + (k == 0 ? 0 : prev[i - gap]);
                cur[i] = i == k * gap ? take : std::max(cur[i - 1], take);
            }
            ans.push_back(cur.back());
            prev.swap(cur);
        }
        return ans;
    }

    // gap 個ずつのブロックに分割。末尾の不足分は選択不可とする。
    // dp[x*gap+y][k] は左 x 個・右 y 個を禁止して k 個選んだ最大和の符号反転。
    using Table = std::vector<std::vector<long>>;
    auto solve = [&](auto& self, int l, int r) -> Table {
        Table dp(gap * gap);
        if (r - l == 1) {
            int start = l * gap;
            for (int x = 0; x < gap; ++x) {
                for (int y = 0; y < gap; ++y) {
                    auto& v = dp[x * gap + y];
                    v.push_back(0);
                    int end = std::min(gap - y, n - start);
                    if (x < end) v.push_back(-*std::max_element(weights.begin() + start + x, weights.begin() + start + end));
                }
            }
            return dp;
        }

        int mid = std::midpoint(l, r);
        Table left = self(self, l, mid), right = self(self, mid, r);
        // k-1 個と k+1 個の最適解を重複込みで整列し、交互に分ければ合法な k 個の解が 2 組できる。
        // よって符号反転後の各列は凸。分割点の両側で計 gap-1 個を禁止し、全ての配分を試す。
        for (int x = 0; x < gap; ++x) {
            for (int y = 0; y < gap; ++y) {
                auto& v = dp[x * gap + y];
                for (int j = 0; j < gap; ++j) {
                    auto c = min_plus_convolution_convex_convex(left[x * gap + j], right[(gap - 1 - j) * gap + y]);
                    if (v.size() < c.size()) v.resize(c.size(), std::numeric_limits<long>::max());
                    for (int k = 0; k < int(c.size()); ++k) v[k] = std::min(v[k], c[k]);
                }
            }
        }
        return dp;
    };
    auto ans = solve(solve, 0, m)[0];
    for (long& w : ans) w = -w;
    return ans;
}
