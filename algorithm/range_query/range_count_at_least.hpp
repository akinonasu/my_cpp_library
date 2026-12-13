#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>
#include "../../data_structure/fenwick_tree/fenwick_tree.hpp"

// 各 [l, r) で k 回以上現れる値の種類数を入力順に返す。空区間は 0。
// k >= 1 は全区間で共通。T の < は狭義弱順序。n = a.size(), q = queries.size() は int に収まること。
// 比較を O(1) として時間 O((n+q) log(n+2))、追加空間 O(n+q)。
template <class T>
std::vector<int> range_count_at_least(const std::vector<T>& a,
                                      const std::vector<std::pair<int, int>>& queries, int k) {
    assert(k >= 1);
    int n = int(a.size()), q = int(queries.size());
    std::vector<int> ans(q);
    if (q == 0 || k > n) return ans;
    std::vector<int> head(n, -1), next(q);
    for (int j = 0; j < q; ++j) {
        auto [l, r] = queries[j];
        assert(0 <= l && l <= r && r <= n);
        if (r - l < k) continue;
        next[j] = head[r - 1];
        head[r - 1] = j;
    }

    // 同じ値の出現位置を昇順に並べ、右端を延ばすたびに印を移す先と移す前の位置を求める。
    std::vector<int> order(n), add(n, -1), erase(n, -1);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        if (a[i] < a[j]) return true;
        if (a[j] < a[i]) return false;
        return i < j;
    });
    for (int i = 0, start = 0; i < n; ++i) {
        if (i == 0 || a[order[i - 1]] < a[order[i]]) start = i;
        if (i - start + 1 >= k) add[order[i]] = order[i + 1 - k];
        if (i - start + 1 > k) erase[order[i]] = order[i - k];
    }

    // [0, r) で各値の末尾から k 番目にだけ印を置く。その位置が l 以上なら数える。
    FenwickTree<int> bit(n);
    for (int i = 0; i < n; ++i) {
        if (erase[i] >= 0) bit.add(erase[i], -1);
        if (add[i] >= 0) bit.add(add[i], 1);
        for (int j = head[i]; j != -1; j = next[j]) ans[j] = bit.sum(queries[j].first, i + 1);
    }
    return ans;
}
