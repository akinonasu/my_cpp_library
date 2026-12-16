#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

#include "../data_structure/interval_set.hpp"

// assigned[i] は入力順に、採用なら {true, 割り当てた整数}、不採用なら {false, 0}。
struct IntervalAssignment {
    int count = 0;
    std::vector<std::pair<bool, long>> assigned;
};

// 各半開区間 [l, r) から最大 1 個ずつ相異なる整数を選び、採用数を最大化する。
// l <= r。空区間は不採用。区間数 n は int に収まること。時間 O(n log(n+1))、空間 O(n)。
inline IntervalAssignment interval_assignment(const std::vector<std::pair<long, long>>& intervals) {
    int n = int(intervals.size());
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        if (intervals[i].second != intervals[j].second) return intervals[i].second < intervals[j].second;
        return i < j;
    });

    IntervalSet<long> used;
    IntervalAssignment ans;
    ans.assigned.resize(n);
    for (int i : order) {
        auto [l, r] = intervals[i];
        assert(l <= r);
        // 後続の区間が最初の空き x を使う解は、今の区間の割当先と交換できる（右端の昇順）。
        long x = used.mex(l);
        if (x >= r) continue;
        used.insert(x);
        ans.assigned[i] = {true, x};
        ++ans.count;
    }
    return ans;
}
