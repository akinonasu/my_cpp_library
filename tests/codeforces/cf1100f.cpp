#include "algorithm/range_max_subset_xor.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> price(n);
    for (int& x : price) std::cin >> x;

    int q;
    std::cin >> q;
    std::vector<RangeSubsetXorQuery<int>> queries(q);
    for (auto& query : queries) {
        std::cin >> query.l >> query.r;
        --query.l;
    }

    // 元の残高は全ビットが 1。減った金額は、選んだ価格を XOR した値になる。
    for (int ans : range_max_subset_xor(price, queries)) std::cout << ans << '\n';
}
