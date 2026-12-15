#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <queue>
#include <utility>
#include <vector>
#include "bellman_ford.hpp"
#include "max_flow.hpp"

struct MinCostBFlowEdge {
    int from, to;
    long lower, upper, cost;
};

struct MinCostBFlowResult {
    __int128_t cost;
    std::vector<long> flow, potential;
};

// 流出量 - 流入量 = b[v] を満たす最小費用 b フロー。負の上下限・負閉路・自己辺・多重辺も可。
// 不可能なら {false, {}}。可能なら入力順の流量と、残余辺の cost + p[from] - p[to] が非負となる p を返す。
// C = 最大絶対単価。nC、各 upper - lower、下限を引いた後の供給・需要の各総量は long、費用の累積は __int128_t に収める。
// 最大流と費用スケーリングで時間 O(n^2(n+m) log(nC+2))、追加空間 O(n+m)。
inline std::pair<bool, MinCostBFlowResult> min_cost_b_flow(const std::vector<long>& b, const std::vector<MinCostBFlowEdge>& edges) {
    using Wide = __int128_t;
    int n = int(b.size()), m = int(edges.size());
    MaxFlow feasible(n + 2);
    std::vector<Wide> excess(b.begin(), b.end());
    for (auto [u, v, l, r, c] : edges) {
        assert(0 <= u && u < n && 0 <= v && v < n && l <= r);
        assert(Wide(r) - l <= std::numeric_limits<long>::max());
        feasible.add_edge(u, v, r - l);
        excess[u] -= l;
        excess[v] += l;
    }
    Wide supply = 0, demand = 0;
    for (int v = 0; v < n; ++v) {
        if (excess[v] > 0) {
            supply += excess[v];
            feasible.add_edge(n, v, long(excess[v]));
        } else if (excess[v] < 0) {
            demand -= excess[v];
            feasible.add_edge(v, n + 1, long(-excess[v]));
        }
    }
    if (supply != demand || feasible.flow(n, n + 1, long(supply)) != supply) return {false, {}};

    // 実行可能解から残余グラフを作る。単価を n+1 倍すれば、各残余辺の換算単価が
    // -1 以上になった時点で長さ n 以下の負閉路は存在せず、元の費用も最小。
    struct Arc {
        int to;
        long cap;
        Wide cost;
    };
    std::vector<Arc> arcs;
    std::vector<std::vector<int>> g(n);
    Wide eps = 0;
    for (int i = 0; i < m; ++i) {
        auto [u, v, cap, sent] = feasible.get_edge(i);
        Wide c = Wide(edges[i].cost) * (n + 1);
        eps = std::max({eps, c, -c});
        g[u].push_back(2 * i);
        g[v].push_back(2 * i + 1);
        arcs.push_back({v, cap - sent, c});
        arcs.push_back({u, sent, -c});
    }
    std::fill(excess.begin(), excess.end(), 0);
    std::vector<Wide> price(n);
    auto push = [&](int i, long f) {
        arcs[i].cap -= f;
        arcs[i ^ 1].cap += f;
        excess[arcs[i ^ 1].to] -= f;
        excess[arcs[i].to] += f;
    };
    while (eps > 1) {
        eps = (eps + 3) / 4;
        // 換算単価が負の辺を飽和させ、崩れた需給を負の辺だけに流して直す。
        for (int i = 0; i < 2 * m; ++i) {
            const auto& e = arcs[i];
            if (e.cap && e.cost + price[arcs[i ^ 1].to] < price[e.to]) push(i, e.cap);
        }
        std::queue<int> active;
        for (int v = 0; v < n; ++v)
            if (excess[v] > 0) active.push(v);
        std::vector<int> cur(n);
        while (!active.empty()) {
            int u = active.front();
            active.pop();
            while (excess[u] > 0) {
                for (int& j = cur[u]; j < int(g[u].size()); ++j) {
                    int i = g[u][j];
                    auto [v, cap, c] = arcs[i];
                    if (!cap || c + price[u] >= price[v]) continue;
                    bool inactive = excess[v] <= 0;
                    push(i, long(std::min<Wide>(excess[u], cap)));
                    if (inactive && excess[v] > 0) active.push(v);
                    if (!excess[u]) break;
                }
                if (!excess[u]) break;
                // 出口がないとき、最小の換算単価が -eps になるまで u の価格だけを下げる。
                Wide best = std::numeric_limits<Wide>::lowest();
                for (int i : g[u]) {
                    auto [v, cap, c] = arcs[i];
                    if (cap && u != v) best = std::max(best, price[v] - c);
                }
                price[u] = best - eps;
                cur[u] = 0;
            }
        }
    }

    // 元の単価で、仮想始点からの最短距離を整数の双対解にする。
    std::vector<std::vector<std::pair<int, long>>> residual(n + 1);
    for (int v = 0; v < n; ++v) residual[n].emplace_back(v, 0);
    MinCostBFlowResult result{};
    for (int i = 0; i < m; ++i) {
        auto [u, v, l, r, c] = edges[i];
        long f = l + arcs[2 * i + 1].cap;
        result.flow.push_back(f);
        result.cost += Wide(c) * f;
        if (f < r) residual[u].emplace_back(v, c);
        if (f > l) residual[v].emplace_back(u, -c);
    }
    result.potential = bellman_ford(residual, n).dist;
    result.potential.pop_back();
    return {true, std::move(result)};
}
