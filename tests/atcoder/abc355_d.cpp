#include "data_structure/interval_overlap.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<long, long>> intervals(n);
    for (auto& [l, r] : intervals) {
        std::cin >> l >> r;
        // 端点は整数なので、[l, r] を [l, r+1) に直せば端点だけの交差も数えられる。
        ++r;
    }

    IntervalOverlap overlap(intervals);
    long total = 0;
    for (auto [l, r] : intervals) total += overlap.intersect_count(l, r);
    // 自分自身との交差を除くと、各組を両側から 1 回ずつ数えている。
    std::cout << (total - n) / 2 << '\n';
}
