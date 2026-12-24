#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

#include "inversion_window.hpp"

// 静的な列の各 [l, r) の転倒数（l <= i < j < r かつ a[j] < a[i] の組数）を入力順に返す。
// 空区間は 0。T の < は狭義弱順序。n = a.size(), q = queries.size() は int に収まること。
// 比較を O(1) として時間 O((n√(q+1)+q) log(n+2) + q log(q+1))、追加空間 O(n+q)。
template <class T>
std::vector<long> range_inversions(const std::vector<T>& a,
                                   const std::vector<std::pair<int, int>>& queries) {
    if (queries.empty()) return {};
    int n = int(a.size()), q = int(queries.size());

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

    std::vector<long> ans(q);
    if (ids.empty()) return ans;
    InversionWindow window(a);
    for (int i : ids) {
        auto [l, r] = queries[i];
        ans[i] = window.move_to(l, r);
    }
    return ans;
}
