#include "algorithm/non_adjacent_sum.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;

    // best[k] は隣接しない位置をちょうど k 個選んだ最大和。n が奇数なら末尾の一つ手前を使う。
    auto best = max_nonadjacent_sum(a);
    std::cout << best[n / 2] << '\n';
}
