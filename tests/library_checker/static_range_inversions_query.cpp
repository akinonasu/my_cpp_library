#include "algorithm/range_inversions.hpp"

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
    // 転倒数は最大 n(n - 1) / 2 なので 64 bit で受け取る。
    for (long count : range_inversions(a, queries)) std::cout << count << '\n';
}
