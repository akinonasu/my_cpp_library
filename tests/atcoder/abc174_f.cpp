#include "algorithm/range_distinct.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> colors(n);
    for (int& c : colors) std::cin >> c;

    // 1 始まりの閉区間を 0 始まりの半開区間に変換し、全クエリをまとめて渡す。
    std::vector<std::pair<int, int>> queries(q);
    for (auto& [l, r] : queries) {
        std::cin >> l >> r;
        --l;
    }
    for (int count : range_distinct(colors, queries)) std::cout << count << '\n';
}
