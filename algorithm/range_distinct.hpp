#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

// 静的な列の各 [l, r) で異なる値の個数を求め、入力順に返す。空区間は 0。
// T の < は狭義弱順序。n = a.size(), q = queries.size() は int に収まること。
// 比較を O(1) として時間 O((n+q) log(n+2))、追加空間 O(n+q)。
template <class T>
std::vector<int> range_distinct(const std::vector<T>& a,
                                const std::vector<std::pair<int, int>>& queries) {
    if (queries.empty()) return {};
    int n = int(a.size()), q = int(queries.size());
    // 値が同じなら添字が小さい順に並べ、直前の同値要素を求める。
    std::vector<int> order(n), prev(n, -1);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        if (a[i] < a[j]) return true;
        if (a[j] < a[i]) return false;
        return i < j;
    });
    for (int k = 1; k < n; ++k) {
        int i = order[k - 1], j = order[k];
        if (!(a[i] < a[j])) prev[j] = i;
    }

    // r ごとの問い合わせを連結リストにまとめる。
    std::vector<int> head(long(n) + 1, -1), next(q), ans(q);
    for (int i = 0; i < q; ++i) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        next[i] = head[r];
        head[r] = i;
    }

    // 走査済みの各値の最終出現位置だけを 1 にする。r = 0 の答えは初期値 0。
    std::vector<int> bit(n);
    auto add = [&](int i, int x) {
        for (; i < n; i |= i + 1) bit[i] += x;
    };
    int kinds = 0;
    for (int i = 0; i < n; ++i) {
        if (prev[i] == -1) ++kinds;
        else add(prev[i], -1);
        add(i, 1);
        for (int j = head[i + 1]; j != -1; j = next[j]) {
            ans[j] = kinds;
            for (int l = queries[j].first; l > 0; l &= l - 1) ans[j] -= bit[l - 1];
        }
    }
    return ans;
}
