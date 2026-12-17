#include "algorithm/knapsack_item_optima.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, long>> items(n);
    for (auto& [price, value] : items) std::cin >> price >> value;

    // どの商品も単独では買える。必ず買う場合と買わない場合の最大価値を比較する。
    for (auto [without, with] : knapsack_item_optima(m, items)) {
        long take = with.second;
        std::cout << (take > without ? 'A' : take == without ? 'B' : 'C');
    }
    std::cout << '\n';
}
