#pragma once
#include <cassert>
#include <initializer_list>
#include <vector>

// 補グラフの最短距離と経路復元用の親。到達不能なら両方 -1、始点の親も -1。
// order には到達できた頂点だけが距離の非減少順に 1 回ずつ入る。
struct ComplementGraphBfsResult {
    std::vector<int> dist, parent, order;
};

// g[v] に含まれない v 以外の全頂点へ進めるとき、最も近い始点からの距離を求める。
// 頂点は [0, n)。有向でも可。始点が空なら全頂点が到達不能。
// g の隣接リストの総要素数を m として時間 O(n+m+始点数)、追加空間 O(n)。
inline ComplementGraphBfsResult complement_graph_bfs(const std::vector<std::vector<int>>& g, const std::vector<int>& starts) {
    int n = int(g.size());
    ComplementGraphBfsResult res;
    res.dist.assign(n, -1);
    res.parent.assign(n, -1);
    res.order.reserve(n);
    for (int s : starts) {
        assert(0 <= s && s < n);
        if (res.dist[s] == 0) continue;
        res.dist[s] = 0;
        res.order.push_back(s);
    }

    std::vector<int> unseen, blocked_by(n, -1);
    unseen.reserve(n);
    for (int v = 0; v < n; ++v) {
        if (res.dist[v] == -1) unseen.push_back(v);
    }
    for (int i = 0; i < int(res.order.size()) && !unseen.empty(); ++i) {
        int v = res.order[i];
        for (int u : g[v]) {
            assert(0 <= u && u < n);
            blocked_by[u] = v;
        }
        // 進めない頂点だけを前に詰める。残すたびに g の辺を 1 本使い、取り出すのは各頂点 1 回。
        int keep = 0;
        for (int u : unseen) {
            if (blocked_by[u] == v) {
                unseen[keep++] = u;
            } else {
                res.dist[u] = res.dist[v] + 1;
                res.parent[u] = v;
                res.order.push_back(u);
            }
        }
        unseen.resize(keep);
    }
    return res;
}

inline ComplementGraphBfsResult complement_graph_bfs(const std::vector<std::vector<int>>& g, int start) {
    return complement_graph_bfs(g, std::vector<int>{start});
}

// 初期化リストで渡す場合はコピーに追加空間 O(始点数)。
inline ComplementGraphBfsResult complement_graph_bfs(const std::vector<std::vector<int>>& g, std::initializer_list<int> starts) {
    return complement_graph_bfs(g, std::vector<int>(starts));
}
