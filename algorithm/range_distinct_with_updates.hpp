#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

// set(p, x) は a[p] = x、query(l, r) は [l, r) の異なる値の個数を問い合わせる。
// T は T{} で初期化でき、< は狭義弱順序。操作はこの 2 関数で作る。
template <class T>
struct RangeDistinctEvent {
    int l, r;
    T value;

    static RangeDistinctEvent set(int p, const T& x) { return {p, -1, x}; }
    static RangeDistinctEvent query(int l, int r) { return {l, r, T{}}; }
};

// 点代入を含む列の区間種類数をオフラインで求め、query の出現順に返す。空区間は 0。
// N = a.size() + events.size() は int に収まること。T の比較・コピーを O(1) として
// 時間 O(N^(5/3))、追加空間 O(N)。更新がない場合は range_distinct の方が高速。
template <class T>
std::vector<int> range_distinct_with_updates(const std::vector<T>& a,
                                             const std::vector<RangeDistinctEvent<T>>& events) {
    int n = int(a.size());
    std::vector<T> values = a;
    for (const auto& e : events) {
        if (e.r == -1) values.push_back(e.value);
    }
    std::sort(values.begin(), values.end());
    auto rank = [&](const T& x) {
        return int(std::lower_bound(values.begin(), values.end(), x) - values.begin());
    };
    std::vector<int> cur(n), freq(values.size());
    for (int i = 0; i < n; ++i) cur[i] = rank(a[i]);

    struct Query { int l, r, time, id; };
    std::vector<Query> queries;
    std::vector<std::pair<int, int>> updates;
    for (const auto& e : events) {
        if (e.r == -1) {
            assert(0 <= e.l && e.l < n);
            updates.emplace_back(e.l, rank(e.value));
        } else {
            assert(0 <= e.l && e.l <= e.r && e.r <= n);
            queries.push_back({e.l, e.r, int(updates.size()), int(queries.size())});
        }
    }

    // 更新付き Mo 法。左右のブロックの組ごとに時刻を単調に動かす。
    int b = std::max(1, int(std::cbrt(static_cast<long double>(n) * n)));
    std::sort(queries.begin(), queries.end(), [&](const Query& x, const Query& y) {
        if (x.l / b != y.l / b) return x.l / b < y.l / b;
        if (x.r / b != y.r / b) return (x.l / b) & 1 ? x.r > y.r : x.r < y.r;
        return ((x.l / b) ^ (x.r / b)) & 1 ? x.time > y.time : x.time < y.time;
    });
    int l = 0, r = 0, t = 0, kinds = 0;
    auto add = [&](int i) { if (++freq[cur[i]] == 1) ++kinds; };
    auto erase = [&](int i) { if (--freq[cur[i]] == 0) --kinds; };
    auto toggle = [&](int j) {
        auto& [p, x] = updates[j];
        if (l <= p && p < r) erase(p);
        std::swap(cur[p], x);  // 適用時は旧値を、巻き戻し時は新値を残す。
        if (l <= p && p < r) add(p);
    };
    std::vector<int> ans(queries.size());
    for (auto [x, y, time, id] : queries) {
        while (t < time) toggle(t++);
        while (t > time) toggle(--t);
        while (l > x) add(--l);
        while (r < y) add(r++);
        while (l < x) erase(l++);
        while (r > y) erase(--r);
        ans[id] = kinds;
    }
    return ans;
}
