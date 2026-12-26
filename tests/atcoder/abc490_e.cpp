#include "algorithm/bounded_interval_add.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<long> a(n);
    for (auto& x : a) std::cin >> x;
    // 取り除く操作を逆に行うと、長さ 1..K の区間への +1 で a を作る問題になる。
    std::cout << min_bounded_interval_add_count(a, k) << '\n';
}
