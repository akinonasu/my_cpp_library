#include "algorithm/range_query/range_distinct.hpp"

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
    for (auto& [l, r] : queries) std::cin >> l >> r;
    for (int count : range_distinct(a, queries)) std::cout << count << '\n';
}
