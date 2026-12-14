#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

// 静的な整数列の各 [l, r) に含まれない最小の非負整数を入力順に返す。空区間は 0。
// n = a.size(), q = queries.size() は int に収まること。負数と n より大きい値は無視する。
// 時間 O((n+q) log(n+2))、追加空間 O(n+q)。
template <class T>
std::vector<int> range_mex(const std::vector<T>& a,
                           const std::vector<std::pair<int, int>>& queries) {
    if (queries.empty()) return {};
    assert(a.size() <= std::numeric_limits<int>::max() && queries.size() <= std::numeric_limits<int>::max());
    int n = int(a.size()), q = int(queries.size());
    std::vector<int> head(long(n) + 1, -1), next(q), ans(q);
    for (int i = 0; i < q; ++i) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        next[i] = head[r];
        head[r] = i;
    }

    // 葉 x に値 x の最後の出現位置、内部節点にその区間の最小値を持つ。
    long size = std::bit_ceil(unsigned(n) + 1);
    std::vector<int> last(2 * size, -1);
    for (int i = 0; i < n; ++i) {
        auto x = __uint128_t(a[i]);  // 負数は符号なしへの変換で n より大きくなる。
        if (x <= unsigned(n)) {
            long v = size + int(x);
            last[v] = i;
            for (v /= 2; v > 0; v /= 2) last[v] = std::min(last[2 * v], last[2 * v + 1]);
        }
        // r = 0 の答えは初期値 0。r = i+1 では最終出現が l 未満の最初の葉を探す。
        for (int j = head[i + 1]; j != -1; j = next[j]) {
            int l = queries[j].first;
            long v = 1;
            while (v < size) v = 2 * v + (last[2 * v] >= l);
            ans[j] = int(v - size);  // [0, n] の中に必ず見つかる。
        }
    }
    return ans;
}
