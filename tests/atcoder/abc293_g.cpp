#include "algorithm/range_frequency_sum.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::vector<std::pair<int, int>> queries(q);
    for (auto& [l, r] : queries) {
        std::cin >> l >> r;
        --l;
    }

    // 同じ値が c 個なら、そのうち 3 個を選ぶ組数は cC3。
    auto answer = range_frequency_sum(a, queries, [](long c) { return c * (c - 1) * (c - 2) / 6; });
    for (long x : answer) std::cout << x << '\n';
}
