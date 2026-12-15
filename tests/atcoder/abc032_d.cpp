#include "algorithm/knapsack.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long capacity;
    std::cin >> n >> capacity;
    std::vector<KnapsackItem> items(n);
    long max_weight = 0, total_weight = 0;
    for (auto& item : items) {
        // 入力は価値、重さの順。個数は既定値の 1 のまま使う。
        std::cin >> item.v >> item.w;
        max_weight = std::max(max_weight, item.w);
        total_weight += item.w;
    }

    if (n <= 30) {
        std::cout << knapsack_01_meet_in_the_middle(capacity, items) << '\n';
    } else if (max_weight <= 1000) {
        // 容量が大きくても、重さの総和（高々 20 万）までの DP で十分。
        std::cout << knapsack_bounded_naive(std::min(capacity, total_weight), items) << '\n';
    } else {
        // 残るケースでは各価値が 1000 以下なので、価値ごとの最小重量を求める。
        std::cout << knapsack_bounded_by_value(capacity, items) << '\n';
    }
}
