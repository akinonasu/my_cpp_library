#include "algorithm/interval_tiling.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> intervals(n);
    for (auto& [l, r] : intervals) std::cin >> l >> r;

    // 半開区間 [l, r) と [r, s) は隙間なくつながるので、端点が接する場合もまとめる。
    for (auto [l, r] : merge_intervals(std::move(intervals))) {
        std::cout << l << ' ' << r << '\n';
    }
}
