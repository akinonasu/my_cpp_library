#pragma once
#include <algorithm>
#include <cassert>
#include <tuple>
#include <utility>
#include <vector>

// dist は最小辺数、parent_edge[v] は g[parent[v]] 内の採用辺の添字。
// 到達不能なら 3 値とも -1。始点の親・親辺も -1。
// order は到達頂点を辺数、次に経路のラベル列の辞書順で並べたもの。
struct LexicographicBfsResult {
    std::vector<int> dist, parent, parent_edge, order;
};

// start から各頂点への最小辺数の経路のうち、辺ラベル列が辞書順最小のものを 1 つ選ぶ。
// 頂点は [0, n)、辺は {行き先, ラベル}。ラベル 1 個を 1 文字とし、< は狭義弱順序。
// ラベルの比較が O(1) のとき、時間 O(m + n log(n+1))、追加空間 O(n)。
template <class T>
LexicographicBfsResult lexicographic_bfs(const std::vector<std::vector<std::pair<int, T>>>& g, int start) {
    int n = int(g.size());
    assert(0 <= start && start < n);
    LexicographicBfsResult res;
    res.dist.assign(n, -1);
    res.parent.assign(n, -1);
    res.parent_edge.assign(n, -1);
    res.order.reserve(n);
    res.dist[start] = 0;
    res.order.push_back(start);

    // 同じ長さの列は、最後の 1 辺を除いた列の順位と最後のラベルだけで比較できる。
    std::vector<int> rank(n);
    auto key = [&](int p, int e) { return std::tie(rank[p], g[p][e].second); };
    auto best = [&](int v) { return key(res.parent[v], res.parent_edge[v]); };
    auto less = [&](int a, int b) { return best(a) < best(b); };

    for (int l = 0, r = 1; l < r;) {
        for (int i = l; i < r; ++i) {
            int v = res.order[i];
            for (int e = 0; e < int(g[v].size()); ++e) {
                int u = g[v][e].first;
                assert(0 <= u && u < n);
                if (res.dist[u] == -1) {
                    res.dist[u] = res.dist[v] + 1;
                    res.order.push_back(u);
                } else if (res.dist[u] != res.dist[v] + 1 || !(key(v, e) < best(u))) {
                    continue;
                }
                res.parent[u] = v;
                res.parent_edge[u] = e;
            }
        }

        // 次の層の各頂点を 1 度だけ並べる。同じ列の親は次の辺で比較するため同順位にする。
        l = r;
        r = int(res.order.size());
        std::sort(res.order.begin() + l, res.order.end(), less);
        for (int i = l; i < r; ++i) {
            if (i > l) rank[res.order[i]] = rank[res.order[i - 1]] + less(res.order[i - 1], res.order[i]);
        }
    }
    return res;
}
