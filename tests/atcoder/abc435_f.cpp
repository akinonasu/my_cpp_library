#include "graph/cartesian_tree.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> neg(n), pos(n + 1);
    for (int i = 0; i < n; ++i) {
        int h;
        std::cin >> h;
        neg[i] = -h;
        pos[h] = i;
    }

    // 高さを反転して各区間の最高のタワーを根にする。移動先は必ずその子孫。
    // 逆側を先に切り離せば左右どちらの子にも移れ、途中の子を経由しても距離は減らない。
    auto tree = cartesian_tree(neg);
    std::vector<long> dp(n);
    // 低い塔から順に、各部分木の根からの最長距離を親へ伝える。
    for (int h = 1; h < n; ++h) {
        int v = pos[h], p = tree.parent[v];
        dp[p] = std::max(dp[p], dp[v] + std::abs(v - p));
    }
    std::cout << dp[tree.root] << '\n';
}
