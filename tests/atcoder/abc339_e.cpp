#include "data_structure/segtree/segtree.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, d;
    std::cin >> n >> d;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // dp[x] は末尾が x の部分列の最大長。直前の値が [x-D, x+D] なら x を追加できる。
    int size = *std::max_element(a.begin(), a.end()) + 1;
    RangeMax<int> dp(std::vector<int>(size, 0));
    for (int x : a) {
        int best = dp.prod(std::max(0, x - d), std::min(size, x + d + 1));
        dp.set(x, best + 1);
    }
    std::cout << dp.all_prod() << '\n';
}
