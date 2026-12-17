#include "graph/directed_cycle_periods.hpp"

#include <initializer_list>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        std::vector<std::vector<int>> g(n);
        for (int i = 0; i < m; ++i) {
            int u, v;
            std::cin >> u >> v;
            g[u - 1].push_back(v - 1);
        }

        // 十分大きな歩数なら、頂点 1 に戻れるのは正の周期の倍数のときだけ。
        // 10^(10^100) が周期で割り切れるかは、2 と 5 を取り除いて判定する。
        int period = directed_cycle_periods(g)[0];
        for (int p : {2, 5}) {
            while (period > 0 && period % p == 0) period /= p;
        }
        std::cout << (period == 1 ? "Yes\n" : "No\n");
    }
}
