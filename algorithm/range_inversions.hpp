#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <numeric>
#include <utility>
#include <vector>

// 静的な列の各 [l, r) の転倒数（l <= i < j < r かつ a[j] < a[i] の組数）を入力順に返す。
// 空区間は 0。T の < は狭義弱順序。n = a.size(), q = queries.size() は int に収まること。
// 比較を O(1) として時間 O((n√(q+1)+q) log(n+2) + q log(q+1))、追加空間 O(n+q)。
template <class T>
std::vector<long> range_inversions(const std::vector<T>& a,
                                   const std::vector<std::pair<int, int>>& queries) {
    if (queries.empty()) return {};
    int n = int(a.size()), q = int(queries.size());
    // < のみで座標圧縮する。等しい値は同じ順位にする。
    std::vector<int> order(n), rank(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });
    int kinds = 0;
    for (int k = 0; k < n; ++k) {
        if (k == 0 || a[order[k - 1]] < a[order[k]]) ++kinds;
        rank[order[k]] = kinds - 1;
    }

    // Mo 法。左端のブロックごとに右端の走査方向を反転する。
    int width = std::max(1, int(n / std::sqrt(static_cast<long double>(q))));
    std::vector<int> ids;
    ids.reserve(q);
    for (int i = 0; i < q; ++i) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        if (r - l >= 2) ids.push_back(i);
    }
    std::sort(ids.begin(), ids.end(), [&](int i, int j) {
        auto [l, r] = queries[i];
        auto [x, y] = queries[j];
        if (l / width != x / width) return l / width < x / width;
        return (l / width) & 1 ? r > y : r < y;
    });

    std::vector<int> bit(kinds);
    auto add = [&](int i, int x) {
        for (; i < kinds; i |= i + 1) bit[i] += x;
    };
    auto sum = [&](int r) {
        int cnt = 0;
        for (; r > 0; r &= r - 1) cnt += bit[r - 1];
        return cnt;
    };
    int l = 0, r = 0;
    long inv = 0;
    std::vector<long> ans(q);
    for (int i : ids) {
        auto [x, y] = queries[i];
        // 左端はそれより小さい値、右端はそれより大きい値の個数だけ寄与する。
        while (l > x) {
            int v = rank[--l];
            inv += sum(v);
            add(v, 1);
        }
        while (r < y) {
            int v = rank[r];
            inv += r - l - sum(v + 1);
            add(v, 1);
            ++r;
        }
        while (l < x) {
            int v = rank[l++];
            inv -= sum(v);
            add(v, -1);
        }
        while (r > y) {
            int v = rank[r - 1];
            inv -= r - l - sum(v + 1);
            add(v, -1);
            --r;
        }
        ans[i] = inv;
    }
    return ans;
}
