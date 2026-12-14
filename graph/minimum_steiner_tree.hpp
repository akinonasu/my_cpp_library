#pragma once
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

// 非負重みの無向辺 {u, v, cost} を 1 本ずつ与え、指定頂点をすべて結ぶ最小コストと元の辺番号を返す。
// 多重辺・自己ループ可。異なる指定頂点が 1 個以下なら {0, {}}、結べなければ {-1, {}}。
// 頂点数 n、辺数 m は int、最小コストは long に収まること。異なる指定頂点数 k は小さいこと (k <= 31)。
// 時間 O(terminals.size() + 3^k n + 2^k (n+m) log(n+m+2))、追加空間 O(2^k n + m)。
struct MinimumSteinerTree {
    long cost;
    std::vector<int> edge_ids;
};

inline MinimumSteinerTree minimum_steiner_tree(int n, const std::vector<std::tuple<int, int, long>>& edges, const std::vector<int>& terminals) {
    assert(n >= 0);
    std::vector<char> seen(n);
    std::vector<int> x;
    for (int v : terminals) {
        assert(0 <= v && v < n);
        if (!seen[v]) x.push_back(v);
        seen[v] = true;
    }
    if (x.size() <= 1) return {0, {}};

    std::vector<std::vector<std::pair<int, int>>> g(n);
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [u, v, w] = edges[i];
        assert(0 <= u && u < n && 0 <= v && v < n && w >= 0);
        g[u].emplace_back(v, i);
        g[v].emplace_back(u, i);
    }

    // x.back() は最後の合流点に固定し、残りの指定頂点だけをビットで管理する。
    // dp[mask][v] は mask の指定頂点と v を結ぶ最小値。遷移は部分集合の分割か、辺の追加。
    int bits = int(x.size()) - 1;
    assert(bits < std::numeric_limits<int>::digits);
    int size = 1 << bits;
    using Wide = __int128_t;
    constexpr Wide inf = std::numeric_limits<Wide>::max() / 2;
    std::vector dp(size, std::vector<Wide>(n, inf));
    std::vector prev(size, std::vector<int>(n)); // 正: 分割した部分集合、負: 辺番号のビット反転、0: 始点
    for (int i = 0; i < bits; ++i) dp[1 << i][x[i]] = 0;

    for (int mask = 1; mask < size; ++mask) {
        auto& d = dp[mask];
        for (int a = (mask - 1) & mask; a; a = (a - 1) & mask) {
            int b = mask ^ a;
            if (a > b) continue;
            for (int v = 0; v < n; ++v) {
                Wide cost = dp[a][v] + dp[b][v];
                if (cost >= d[v]) continue;
                d[v] = cost;
                prev[mask][v] = a;
            }
        }

        // 各合流点の値を初期距離として多始点 Dijkstra を行う。
        // 木の辺数は n 未満。重みを n*w+1 にすると同コストなら辺数が最小になり、重み 0 の閉路も残らない。
        using State = std::pair<Wide, int>;
        std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
        for (int v = 0; v < n; ++v) {
            if (d[v] != inf) pq.emplace(d[v], v);
        }
        while (!pq.empty()) {
            auto [cost, u] = pq.top();
            pq.pop();
            if (cost != d[u]) continue;
            for (auto [v, id] : g[u]) {
                Wide next = cost + Wide(n) * std::get<2>(edges[id]) + 1;
                if (next >= d[v]) continue;
                d[v] = next;
                prev[mask][v] = ~id;
                pq.emplace(next, v);
            }
        }
    }

    Wide best = dp.back()[x.back()];
    if (best == inf) return {-1, {}};
    assert(best / n <= std::numeric_limits<long>::max());
    MinimumSteinerTree res{long(best / n), {}};
    auto restore = [&](auto&& self, int mask, int v) -> void {
        while (prev[mask][v] < 0) {
            int id = ~prev[mask][v];
            res.edge_ids.push_back(id);
            auto [a, b, w] = edges[id];
            v = v == a ? b : a;
        }
        int a = prev[mask][v];
        if (!a) return;
        self(self, a, v);
        self(self, mask ^ a, v);
    };
    restore(restore, size - 1, x.back());
    return res;
}
