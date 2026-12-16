#include "algorithm/knapsack.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long capacity;
    std::cin >> n >> capacity;
    std::vector<KnapsackItem> items(n);
    for (auto& item : items) std::cin >> item.w >> item.v >> item.m;

    // 容量は最大 20 億だが、各品物の重さは 1〜3。重さが小さい場合の個数制限付き DP を使う。
    std::cout << knapsack_bounded_small_weight(capacity, items) << '\n';
}
