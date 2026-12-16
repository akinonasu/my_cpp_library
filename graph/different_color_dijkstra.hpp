#pragma once
#include <cassert>
#include <functional>
#include <limits>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

// 各頂点 v について、color[s] != color[v] の始点 s から v への最短距離を返す。
// 到達不能・long の上限超過は -1。辺の重みは非負。色は任意の int、始点は空・重複可。
// 頂点数 n、辺数 m、始点数 k として時間 O(n + k + m log(m+2))、追加空間 O(n+m)。
inline std::vector<long> different_color_dijkstra(const std::vector<std::vector<std::pair<int, long>>>& g, const std::vector<int>& starts, const std::vector<int>& color) {
    int n = int(g.size());
    assert(int(color.size()) == n);
    std::vector<long> dist(n, -1);
    std::vector<int> first(n, -1);
    std::vector<char> full(n);
    using State = std::tuple<long, int, int>;  // 距離、頂点、始点
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

    // この先どの頂点でも除外されるのは 1 色だけ。異なる 2 色まで確定すれば十分。
    auto needed = [&](int v, int s) {
        return !full[v] && (first[v] == -1 || color[first[v]] != color[s]);
    };
    auto settle = [&](long d, int v, int s) {
        if (!needed(v, s)) return;
        if (first[v] == -1) first[v] = s;
        else full[v] = true;
        if (dist[v] == -1 && color[s] != color[v]) dist[v] = d;

        for (auto [to, cost] : g[v]) {
            assert(0 <= to && to < n && cost >= 0);
            if (!needed(to, s) || cost > std::numeric_limits<long>::max() - d) continue;
            pq.emplace(d + cost, to, s);
        }
    };

    for (int s : starts) {
        assert(0 <= s && s < n);
        settle(0, s, s);
    }
    while (!pq.empty()) {
        auto [d, v, s] = pq.top();
        pq.pop();
        settle(d, v, s);
    }
    return dist;
}
