#include "algorithm/range_lis.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> p(n);
    for (int& x : p) std::cin >> x;
    std::vector<std::pair<int, int>> queries(q);
    for (auto& [l, r] : queries) std::cin >> l >> r;
    for (int len : range_lis(p, queries)) std::cout << len << '\n';
}
