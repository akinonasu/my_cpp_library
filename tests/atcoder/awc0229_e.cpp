#include "algorithm/inversion_num.hpp"
#include "data_structure/interval_overlap.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<long, long>> intervals;
    intervals.reserve(n);
    for (int i = 0; i < n; ++i) {
        long x, r;
        std::cin >> x >> r;
        // 円の射影は閉区間。整数端点なので右端に1を足して接触も数える。
        intervals.emplace_back(x - r, x + r + 1);
    }

    IntervalOverlap overlap(intervals);
    long twice = 0;
    for (auto [l, r] : intervals) twice += overlap.intersect_count(l, r) - 1;

    // 円周が交わらないのは、射影が離れるか片方が両端とも厳密に内側にある場合。
    // 左端が同じときは右端も昇順にし、厳密な包含だけを転倒数で数える。
    std::sort(intervals.begin(), intervals.end());
    std::vector<long> right;
    right.reserve(n);
    for (auto [l, r] : intervals) right.push_back(r);
    std::cout << twice / 2 - inversion_number(right) << '\n';
}
