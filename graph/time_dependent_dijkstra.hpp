#pragma once
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

// 時刻依存の単一始点最短路。start_time >= 0 から各頂点への最早到着時刻を返す。未到達・long の上限超過は -1。
// g[v] の辺は {行き先, 辺情報}。arrival(t, 辺情報) は時刻 t から待機も含めた最早到着時刻 (>= t) を
// 符号付き整数で返し、通行不能なら -1 を返す。各辺で -1 を無限大とみなして t に関し広義単調増加 (FIFO) が必要。
// 桁あふれの恐れがあれば arrival 内の演算前に __int128_t に広げ、そのまま返せる。
// arrival が O(1) のとき、頂点数 n、辺数 m として時間 O(n + m log(m+2))、追加空間 O(n+m)。
template <class T, class F>
std::vector<long> time_dependent_dijkstra(const std::vector<std::vector<std::pair<int, T>>>& g, int start, F arrival, long start_time = 0) {
    int n = int(g.size());
    assert(0 <= start && start < n && start_time >= 0);
    std::vector<long> dist(n, -1);
    using State = std::pair<long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    dist[start] = start_time;
    pq.emplace(start_time, start);

    while (!pq.empty()) {
        auto [t, v] = pq.top();
        pq.pop();
        if (t != dist[v]) continue;
        for (const auto& [to, edge] : g[v]) {
            assert(0 <= to && to < n);
            __int128_t next = arrival(t, edge);
            assert(next == -1 || next >= t);
            if (next == -1 || next > std::numeric_limits<long>::max()) continue;
            if (dist[to] != -1 && dist[to] <= next) continue;
            dist[to] = long(next);
            pq.emplace(dist[to], to);
        }
    }
    return dist;
}
