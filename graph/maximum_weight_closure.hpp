#pragma once
#include <cassert>
#include <limits>
#include <utility>
#include <vector>
#include "max_flow.hpp"

// 辺 u → v を「u を選ぶなら v も選ぶ」として、{最大重み和, 全最適解に共通の頂点の昇順列} を返す。
// その共通部分も最適解。空集合可。閉路・自己ループ・多重辺可。正の重みの合計は long に収まること。
// n 頂点 m 辺のとき 2(n+m) は int に収まること。時間 O(n^2(n+m))、追加空間 O(n+m)。
inline std::pair<long, std::vector<int>> maximum_weight_closure(const std::vector<std::vector<int>>& g, const std::vector<long>& weight) {
    assert(g.size() == weight.size());
    int n = int(g.size()), s = n, t = n + 1;
    MaxFlow flow(n + 2);
    constexpr long inf = std::numeric_limits<long>::max();
    long total = 0;
    for (int u = 0; u < n; ++u) {
        // s 側を選ぶ。選ばない利益と、選んだ費用だけをカット容量に加える。
        long w = weight[u];
        if (w > 0) {
            assert(w <= inf - total);
            total += w;
            flow.add_edge(s, u, w);
        } else if (w < 0) {
            flow.add_edge(u, t, w == std::numeric_limits<long>::min() ? inf : -w);
        }
        for (int v : g[u]) {
            assert(0 <= v && v < n);
            flow.add_edge(u, v, inf);
        }
    }

    // 空集合のカット容量は total。これを下回るカットでは依存辺も LONG_MIN の費用辺も切れない。
    long cut = flow.flow(s, t);
    if (cut == total) return {0, {}};

    // 残余辺で s から届く頂点はどの最小カットでも s 側で、それだけでも最小カットになる。
    auto side = flow.min_cut(s);
    std::vector<int> chosen;
    for (int u = 0; u < n; ++u) {
        if (side[u]) chosen.push_back(u);
    }
    return {total - cut, std::move(chosen)};
}
