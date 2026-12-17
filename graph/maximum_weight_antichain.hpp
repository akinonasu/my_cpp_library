#pragma once
#include <cassert>
#include <limits>
#include <utility>
#include <vector>
#include "max_flow.hpp"

// DAG で、どの 2 頂点間にも有向パスがない集合（反鎖）の {最大重み, 選んだ頂点の昇順列} を返す。
// 頂点重みは非負、総和は long に収まること。空なら {0, {}}。多重辺可、推移閉包は不要。
// n 頂点 m 辺のとき 2(3n+m) は int に収まること。時間 O(n^2(n+m))、追加空間 O(n+m)。
inline std::pair<long, std::vector<int>> maximum_weight_antichain(const std::vector<std::vector<int>>& g, const std::vector<long>& weight) {
    assert(g.size() == weight.size());
    int n = int(g.size()), s = 2 * n, t = s + 1;
    MaxFlow flow(t + 1);
    // 正の重みがあれば、その 1 頂点を選ぶだけでカット容量は総和未満。総和が long の最大値でもよい。
    constexpr long inf = std::numeric_limits<long>::max();
    long total = 0;
    for (int u = 0; u < n; ++u) {
        assert(0 <= weight[u] && weight[u] <= inf - total);
        total += weight[u];
        flow.add_edge(s, u, weight[u]);
        flow.add_edge(n + u, t, weight[u]);

        // 左 u から右 v への移動を、右から左へ戻る辺でつなぎ、間接的な到達も禁止する。
        flow.add_edge(n + u, u, inf);
        for (int v : g[u]) {
            assert(0 <= v && v < n);
            flow.add_edge(u, n + v, inf);
        }
    }

    // 左だけが s 側なら重みを支払わずに済む。逆に任意の反鎖とその子孫を左、子孫のみを右の s 側に置ける。
    long cut = flow.flow(s, t);
    auto side = flow.min_cut(s);
    std::vector<int> chosen;
    for (int u = 0; u < n; ++u) {
        if (side[u] && !side[n + u]) chosen.push_back(u);
    }
    return {total - cut, std::move(chosen)};
}
