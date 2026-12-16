#include "algorithm/subset_sum_bitset.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> times(n);
    for (int& t : times) std::cin >> t;

    // 短い方のオーブンの使用時間を、合計の半分を超えない範囲で最大にする。
    int total = std::accumulate(times.begin(), times.end(), 0);
    auto possible = subset_sum_bitset(times, total / 2);
    int shorter = total / 2;
    while (!possible[shorter]) --shorter;
    std::cout << total - shorter << '\n';
}
