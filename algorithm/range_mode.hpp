#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <numeric>
#include <utility>
#include <vector>

// 各 [l, r) の最頻値の最初の添字と出現回数を問い合わせ順に返す。同率なら最小の値。
// 空区間は {-1, 0}。値の < は狭義弱順序、n = a.size(), q = queries.size() は int に収まること。
// 比較 O(1) として時間 O(n log(n+2) + q log(q+2) + n√q + q√n)、追加空間 O(n+q)。
struct RangeMode {
    int index, frequency;
};

template <class T>
std::vector<RangeMode> range_mode(const std::vector<T>& a,
                                  const std::vector<std::pair<int, int>>& queries) {
    int n = int(a.size()), q = int(queries.size());
    std::vector<RangeMode> ans(q, {-1, 0});
    std::vector<int> ids;
    for (int i = 0; i < q; ++i) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        if (l < r) ids.push_back(i);
    }
    if (ids.empty()) return ans;

    // 同じ値の添字を昇順に並べ、値の順位 v ごとに [start[v], start[v+1]) を割り当てる。
    std::vector<int> order(n), rank(n), start;
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        if (a[i] < a[j]) return true;
        if (a[j] < a[i]) return false;
        return i < j;
    });
    for (int k = 0; k < n; ++k) {
        if (k == 0 || a[order[k - 1]] < a[order[k]]) start.push_back(k);
        rank[order[k]] = int(start.size()) - 1;
    }
    int kinds = int(start.size());
    start.push_back(n);

    // 値も平方分割。各ブロックで、頻度 f の値が何種類あるかを f > 0 について持つ。
    // 頻度はブロックに属する元の要素数以下なので、表の長さの総和は O(n)。
    int width = int(std::sqrt(static_cast<long double>(kinds)));
    int blocks = (kinds - 1) / width + 1;
    std::vector<int> count(kinds), best(blocks), block(kinds);
    std::vector<std::vector<int>> hist(blocks);
    for (int v = 0; v < kinds; ++v) block[v] = v / width;
    for (int b = 0; b < blocks; ++b) {
        int l = b * width, r = l + std::min(width, kinds - l);
        hist[b].resize(long(start[r]) - start[l] + 1);
    }
    auto change = [&](int v, int delta) {
        int b = block[v], f = count[v];
        if (f && --hist[b][f] == 0 && f == best[b]) --best[b];
        f = count[v] += delta;
        if (f) ++hist[b][f];
        best[b] = std::max(best[b], f);
    };

    // Mo 法。左端のブロックごとに右端の走査方向を反転する。
    int step = std::max(1, int(n / std::sqrt(static_cast<long double>(ids.size()))));
    std::sort(ids.begin(), ids.end(), [&](int i, int j) {
        auto [l, r] = queries[i];
        auto [x, y] = queries[j];
        if (l / step != x / step) return l / step < x / step;
        return (l / step) & 1 ? r > y : r < y;
    });
    int l = 0, r = 0;
    for (int i : ids) {
        auto [x, y] = queries[i];
        while (l > x) change(rank[--l], 1);
        while (r < y) change(rank[r++], 1);
        while (l < x) change(rank[l++], -1);
        while (r > y) change(rank[--r], -1);
        int b = int(std::max_element(best.begin(), best.end()) - best.begin());
        int v = b * width;
        while (count[v] != best[b]) ++v;
        auto it = std::lower_bound(order.begin() + start[v], order.begin() + start[v + 1], l);
        ans[i] = {*it, best[b]};
    }
    return ans;
}
