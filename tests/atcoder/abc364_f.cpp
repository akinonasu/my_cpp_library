#include "data_structure/interval_set.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<std::array<int, 3>> queries(q);
    for (auto& [c, l, r] : queries) std::cin >> l >> r >> c;
    std::sort(queries.begin(), queries.end());
    IntervalSet<int> covered;
    long ans = 0;
    for (auto [c, l, r] : queries) {
        // 新しい星の中心を接続する 1 辺と、初めてつながる元頂点間の隙間。
        ans += long(c) * (1 + covered.insert(l, r));
    }
    std::cout << (covered.total_length() == n - 1 ? ans : -1) << '\n';
}
