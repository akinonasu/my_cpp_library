#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

#include "mo.hpp"

// 静的な列の各 [l, r) で、値 v ごとの出現回数 c_v に対する Σ_v score(c_v) を入力順に返す。
// 空区間は 0。T の < は狭義弱順序。score(c) (0 <= c <= n) は O(1) の純粋な関数で、score(0) = 0。
// n = a.size(), q = queries.size() は int、全 score 値と各答えは long に収まること。
// 比較 O(1) として時間 O(n log(n+1)+n√(q+1)+q log(q+1))、追加空間 O(n+q)。
template <class T, class F>
std::vector<long> range_frequency_sum(const std::vector<T>& a, const std::vector<std::pair<int, int>>& queries, F score) {
    if (queries.empty()) return {};
    int n = int(a.size()), q = int(queries.size());

    // < で同値な要素は同じ順位にする。元の値のコピーは不要。
    std::vector<int> rank(n);
    int kinds = 0;
    {
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });
        for (int k = 0; k < n; ++k) {
            if (k == 0 || a[order[k - 1]] < a[order[k]]) ++kinds;
            rank[order[k]] = kinds - 1;
        }
    }

    // 同じ値を 1 個増やすときの差分だけ前計算する。
    // 差分と移動中の総和は long からはみ出す場合もある。
    std::vector<__int128_t> delta(n);
    long prev = score(0);
    assert(prev == 0);
    for (int i = 0; i < n; ++i) {
        long next = score(i + 1);
        delta[i] = __int128_t(next) - prev;
        prev = next;
    }
    std::vector<int> count(kinds);
    __int128_t total = 0;
    std::vector<long> answer(q);
    auto add = [&](int i) { total += delta[count[rank[i]]++]; };
    auto remove = [&](int i) { total -= delta[--count[rank[i]]]; };
    mo(n, queries, add, remove, [&](int id) {
        assert(std::numeric_limits<long>::min() <= total && total <= std::numeric_limits<long>::max());
        answer[id] = long(total);
    });
    return answer;
}
