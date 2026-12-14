#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

// 静的な列の各 [l, r) で、等しい値を持つ 2 要素の添字の差の最小値を入力順に返す。
// 空区間など該当する組がない場合は -1。T の < は狭義弱順序。長さ n と問い合わせ数 q は int に収まること。
// 比較を O(1) として時間 O((n+q) log(n+2))、追加空間 O(n+q)。
template <class T>
std::vector<int> range_min_equal_distance(const std::vector<T>& a,
                                          const std::vector<std::pair<int, int>>& queries) {
    if (queries.empty()) return {};
    int n = int(a.size()), q = int(queries.size());
    // 最短の組は同じ値の出現位置の中で隣り合う。各位置から 1 つ前の出現位置を求める。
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

    std::vector<int> head(long(n) + 1, -1), next(q), ans(q, -1);
    for (int i = 0; i < q; ++i) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        next[i] = head[r];
        head[r] = i;
    }

    // 右端を進めながら、組 (p, i) の距離を p に記録する。添字を反転した Fenwick 木で
    // p >= l に対応する区間の最小値を取る。距離は必ず n 未満なので n は未登録を表す。
    std::vector<int> bit(n, n);
    for (int i = 0; i < n; ++i) {
        int p = prev[i];
        if (p != -1) {
            for (int k = n - 1 - p; k < n; k |= k + 1) bit[k] = std::min(bit[k], i - p);
        }
        for (int j = head[i + 1]; j != -1; j = next[j]) {
            int best = n;
            for (int k = n - queries[j].first; k > 0; k &= k - 1) best = std::min(best, bit[k - 1]);
            if (best < n) ans[j] = best;
        }
    }
    return ans;
}
