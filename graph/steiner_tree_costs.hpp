#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

// 固定の指定頂点すべてと v を結ぶ最小シュタイナー木の費用を、全頂点 v について返す。
// 非負重みの無向グラフ（両向きに {to, cost}）。多重辺・自己ループ・指定頂点の重複可。
// 指定頂点なしならすべて 0、結べない v は -1。有限の答えは long に収まること。
// 異なる指定頂点数 k は小さいこと (k <= 30)。頂点数 n、辺数 m として
// 時間 O(terminals.size() + 3^k n + 2^k min(n^2+m, (n+m) log(n+m+2)))、追加空間 O(2^k n + m)。
inline std::vector<long> steiner_tree_costs(const std::vector<std::vector<std::pair<int, long>>>& g, const std::vector<int>& terminals) {
    int n = int(g.size());
    if (terminals.empty()) return std::vector<long>(n, 0);
    std::vector<char> seen(n);
    std::vector<int> fixed;
    for (int v : terminals) {
        assert(0 <= v && v < n);
        if (!seen[v]) fixed.push_back(v);
        seen[v] = true;
    }

    // dp[mask][v]: mask の指定頂点と v を結ぶ費用。最終行の v は固定せず全て残す。
    int k = int(fixed.size());
    assert(k < std::numeric_limits<int>::digits);
    int size = 1 << k;
    using Wide = __int128_t;
    constexpr Wide inf = std::numeric_limits<Wide>::max() / 2;
    std::vector dp(size, std::vector<Wide>(n, inf));
    for (int i = 0; i < k; ++i) dp[1 << i][fixed[i]] = 0;

    long arcs = 0;
    for (const auto& adj : g) arcs += long(adj.size());
    bool dense = arcs >= long(n) * n / (1 + std::bit_width(unsigned(n)));
    using State = std::pair<Wide, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    for (int mask = 1; mask < size; ++mask) {
        auto& d = dp[mask];
        // 最下位ビットを含まない側だけを列挙し、v で合流する 2 本の木をつなぐ。
        int rest = mask & (mask - 1);
        for (int a = rest; a; a = (a - 1) & rest) {
            int b = mask ^ a;
            for (int v = 0; v < n; ++v) d[v] = std::min(d[v], dp[a][v] + dp[b][v]);
        }

        // 合流点からさらに道を延ばす。全候補の費用を初期距離にした多始点 Dijkstra。
        if (dense) {
            // 密グラフではヒープを介さず、未確定の最小値を直接探す。
            std::fill(seen.begin(), seen.end(), false);
            for (int i = 0; i < n; ++i) {
                int u = -1;
                for (int v = 0; v < n; ++v) {
                    if (!seen[v] && (u == -1 || d[v] < d[u])) u = v;
                }
                if (d[u] == inf) break;
                seen[u] = true;
                for (auto [v, w] : g[u]) d[v] = std::min(d[v], d[u] + w);
            }
            continue;
        }

        for (int v = 0; v < n; ++v) {
            if (d[v] != inf) pq.emplace(d[v], v);
        }
        while (!pq.empty()) {
            auto [cost, u] = pq.top();
            pq.pop();
            if (cost != d[u]) continue;
            for (auto [v, w] : g[u]) {
                if (cost + w >= d[v]) continue;
                d[v] = cost + w;
                pq.emplace(d[v], v);
            }
        }
    }

    std::vector<long> ans(n, -1);
    for (int v = 0; v < n; ++v) {
        if (dp.back()[v] == inf) continue;
        assert(dp.back()[v] <= std::numeric_limits<long>::max());
        ans[v] = long(dp.back()[v]);
    }
    return ans;
}
