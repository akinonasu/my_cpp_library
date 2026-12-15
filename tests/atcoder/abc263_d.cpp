#include "algorithm/best_prefix.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, l, r;
    std::cin >> n >> l >> r;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 重なった部分は R に上書きされる。最終形は左から L・元の値・R の 3 区間で、どれも空でよい。
    BestMinPrefix dp(n);
    dp.merge_with_empty(std::vector<int>(n, l));
    dp.merge_with_empty(a);
    dp.merge_with_empty(std::vector<int>(n, r));
    std::cout << dp.get_best() << '\n';
}
