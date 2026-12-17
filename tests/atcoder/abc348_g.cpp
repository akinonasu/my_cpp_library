#include "math/convolution/min_plus_convolution.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<long, long>> items(n);
    for (auto& [b, a] : items) std::cin >> a >> b;
    std::sort(items.begin(), items.end());

    // [l,r) から k+1 個選ぶときの max B - sum A の最小値を添字 k に返す。全体で O(N log^2 N)。
    auto solve = [&](auto& self, int l, int r) -> std::vector<long> {
        if (r - l == 1) return {items[l].first - items[l].second};
        int m = (l + r) / 2;
        auto left = self(self, l, m);
        auto right = self(self, m, r);

        // 右から 1 個以上選べば最大の B は右側。左は -A の小さい順の累積和なので凸。
        std::vector<long> cost(m - l + 1);
        for (int i = l; i < m; ++i) cost[i - l + 1] = -items[i].second;
        std::sort(cost.begin() + 1, cost.end());
        for (int i = 1; i <= m - l; ++i) cost[i] += cost[i - 1];
        auto best = min_plus_convolution_convex_arbitrary(cost, right);
        // 左だけから選ぶ場合も比較する。
        for (int k = 0; k < m - l; ++k) best[k] = std::min(best[k], left[k]);
        return best;
    };
    for (long cost : solve(solve, 0, n)) std::cout << -cost << '\n';
}
