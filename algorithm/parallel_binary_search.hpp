#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <vector>

// 共通の更新列で、各質問の判定が初めて真になる時刻を求める。時刻 t は先頭 t 個を適用した状態。
// reset() で初期状態に戻し、apply(i) で更新 i を適用する。check(j) は状態を変えず質問 j を判定。
// 時刻に対して各判定は単調（偽から真）。常に偽なら -1、初期状態で真なら 0。0 <= m < INT_MAX、q >= 0。
// reset は O(log(m+2)) 回。apply・check を O(1) とすれば時間 O((m+q+1) log(m+2))、追加空間 O(m+q+1)。
template <class Reset, class Apply, class Check>
std::vector<int> parallel_binary_search(int m, int q, Reset reset, Apply apply, Check check) {
    assert(0 <= m && m < std::numeric_limits<int>::max() && q >= 0);
    if (q == 0) return {};
    std::vector<int> lo(q, -1), hi(q, m + 1), head(m + 1), next(q);
    while (true) {
        std::fill(head.begin(), head.end(), -1);
        int last = -1;
        for (int j = 0; j < q; ++j) {
            if (lo[j] + 1 == hi[j]) continue;
            int t = lo[j] + int((long(hi[j]) - lo[j]) / 2);
            next[j] = head[t];
            head[t] = j;
            last = std::max(last, t);
        }
        if (last < 0) break;
        reset();
        for (int t = 0; t <= last; ++t) {
            if (t > 0) apply(t - 1);
            for (int j = head[t]; j != -1; j = next[j]) {
                (check(j) ? hi[j] : lo[j]) = t;
            }
        }
    }
    for (int& t : hi)
        if (t > m) t = -1;
    return hi;
}
