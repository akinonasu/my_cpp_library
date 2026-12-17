#include "algorithm/range_knapsack.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<int, long>> items(n);
    for (auto& [w, v] : items) std::cin >> w >> v;

    int q;
    std::cin >> q;
    std::vector<RangeKnapsackQuery> queries(q);
    for (auto& [l, r, capacity] : queries) {
        std::cin >> l >> r >> capacity;
        --l;
    }
    // 品物は固定、容量は最大 500。区間ごとに DP をやり直さず、分割点を共有して一括で解く。
    for (long value : range_knapsack(items, queries)) std::cout << value << '\n';
}
