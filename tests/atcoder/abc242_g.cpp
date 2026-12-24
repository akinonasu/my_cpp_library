#include "algorithm/range_frequency_sum.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n;
    std::vector<int> color(n);
    for (int& c : color) std::cin >> c;
    std::cin >> q;
    std::vector<std::pair<int, int>> queries(q);
    for (auto& [l, r] : queries) {
        std::cin >> l >> r;
        --l;
    }

    // 色ごとの出現回数を c とすると、作れるペアは c / 2 組。
    auto answer = range_frequency_sum(color, queries, [](long c) { return c / 2; });
    for (long x : answer) std::cout << x << '\n';
}
