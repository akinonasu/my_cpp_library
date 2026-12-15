#include "graph/tree_minimum_inversions.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> parent(n, -1);
    std::vector<long> c(n), d(n);
    for (int i = 1; i < n; ++i) std::cin >> parent[i];
    for (auto& x : c) std::cin >> x;
    for (auto& x : d) std::cin >> x;
    auto [cost, order] = tree_minimum_inversions(parent, c, d);
    std::cout << cost << '\n';
    for (int i = 0; i < n; ++i) std::cout << order[i] << (i + 1 == n ? '\n' : ' ');
}
