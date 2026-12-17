#pragma once
#include <numeric>
#include <vector>
#include "scc.hpp"

// 有向グラフの各頂点から出発して戻る正の長さの閉歩道について、辺数の最大公約数を返す。
// 戻れない頂点は 0。同じ強連結成分では値が等しい。頂点は [0,n)、自己ループ・多重辺も可。
// 頂点数 n、辺数 m は int に収まること。時間・追加空間 O(n+m)。
inline std::vector<int> directed_cycle_periods(const std::vector<std::vector<int>>& g) {
    int n = int(g.size());
    StronglyConnectedComponents scc(g);
    const auto& id = scc.ids();
    std::vector<int> depth(n, -1), periods(n), queue;
    for (const auto& group : scc.scc()) {
        int period = 0;
        queue.clear();
        queue.push_back(group.front());
        depth[group.front()] = 0;
        for (int i = 0; i < int(queue.size()); ++i) {
            int u = queue[i];
            for (int v : g[u]) {
                if (id[u] != id[v]) continue;
                if (depth[v] < 0) {
                    depth[v] = depth[u] + 1;
                    queue.push_back(v);
                    continue;
                }
                // v から根へ同じ道で戻ると、この差は 2 本の閉歩道の長さの差。
                // 逆に閉歩道上で差を足すと深さが相殺され、歩道の長さになる。
                int delta = depth[u] + 1 - depth[v];
                if (period == 0) period = delta;
                else if (delta % period != 0) period = std::gcd(period, delta);
            }
        }
        for (int v : group) periods[v] = period;
    }
    return periods;
}
