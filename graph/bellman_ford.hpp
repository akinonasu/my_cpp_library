#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

// 負辺を許す単一始点最短路。dist[v] は reachable[v] && !negative[v] のときのみ有効。
// negative[v] は始点から負閉路を経由して v に到達でき、距離に下限がないことを表す。
struct BellmanFordResult {
    std::vector<long> dist;
    std::vector<int> parent;
    std::vector<bool> reachable, negative;

    // 有限の最短距離があれば {true, 距離}、なければ {false, 0}。O(1)。
    std::pair<bool, long> get_dist(int v) const {
        assert(0 <= v && v < int(dist.size()));
        return {reachable[v] && !negative[v], dist[v]};
    }

    // 有限の最短経路がなければ空。時間・空間は経路長に比例。
    std::vector<int> restore_path(int v) const {
        if (!get_dist(v).first) return {};
        std::vector<int> path;
        for (; v != -1; v = parent[v]) path.push_back(v);
        std::reverse(path.begin(), path.end());
        return path;
    }
};

// 辺は {行き先, 重み}。始点は [0, n)、有限の最短距離は long に収まること。
// 時間 O(n+nm)、追加空間 O(n)。始点から到達できない負閉路は影響しない。
inline BellmanFordResult bellman_ford(const std::vector<std::vector<std::pair<int, long>>>& g, int start) {
    int n = int(g.size());
    assert(0 <= start && start < n);
    BellmanFordResult res;
    res.dist.resize(n);
    res.parent.assign(n, -1);
    res.reachable.resize(n);
    res.negative.resize(n);
    res.reachable[start] = true;
    std::vector<__int128_t> d(n);
    std::vector<int> reached{start}, queue;
    for (int i = 0; i < n; ++i) {
        bool changed = false;
        for (int j = 0; j < int(reached.size()); ++j) {
            int v = reached[j];
            for (auto [u, cost] : g[v]) {
                assert(0 <= u && u < n);
                if (res.reachable[u] && d[u] <= d[v] + cost) continue;
                if (!res.reachable[u]) reached.push_back(u);
                res.reachable[u] = true;
                d[u] = d[v] + cost;
                res.parent[u] = v;
                changed = true;
                if (i == n - 1 && !res.negative[u]) {
                    res.negative[u] = true;
                    queue.push_back(u);
                }
            }
        }
        if (!changed) break;
    }

    // n 回目にも緩和された頂点から、負閉路の影響を伝える。
    for (int i = 0; i < int(queue.size()); ++i) {
        for (auto [u, cost] : g[queue[i]]) {
            if (res.negative[u]) continue;
            res.negative[u] = true;
            queue.push_back(u);
        }
    }
    for (int v = 0; v < n; ++v) {
        if (res.negative[v]) {
            res.parent[v] = -1;
            continue;
        }
        assert(std::numeric_limits<long>::min() <= d[v] && d[v] <= std::numeric_limits<long>::max());
        res.dist[v] = long(d[v]);
    }
    return res;
}
