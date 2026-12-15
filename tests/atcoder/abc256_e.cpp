#include "graph/scc.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    StronglyConnectedComponents g(n);
    for (int v = 0; v < n; ++v) {
        int x;
        std::cin >> x;
        g.add_edge(v, x - 1);
    }
    std::vector<long> cost(n);
    for (long& c : cost) std::cin >> c;

    // 各頂点の出次数が 1 で自己ループがないので、2 頂点以上の強連結成分が閉路。
    // 各閉路で不満度が最小の 1 人の制約を外せば、残りの順序制約をすべて満たせる。
    long ans = 0;
    for (const auto& group : g.scc()) {
        if (group.size() == 1) continue;
        long best = cost[group.front()];
        for (int v : group) best = std::min(best, cost[v]);
        ans += best;
    }
    std::cout << ans << '\n';
}
