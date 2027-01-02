#include "data_structure/segtree/lazy_segtree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, long>>> ending(n + 1);
    for (int i = 0; i < m; ++i) {
        int l, r;
        long a;
        std::cin >> l >> r >> a;
        ending[r].emplace_back(l, a);
    }
    // dp[j] は直近の 1 が j にあるときの得点最大値。j=0 は 1 がない状態。
    RangeAddMax<long> dp(std::vector<long>(n + 1, 0));
    for (int r = 1; r <= n; ++r) {
        dp.set(r, dp.prod(0, r));
        // 右端 r の区間を一度だけ精算する。最後の 1 が l 以上なら加点。
        for (auto [l, a] : ending[r]) dp.apply(l, r + 1, a);
    }
    std::cout << dp.all_prod() << '\n';
}
