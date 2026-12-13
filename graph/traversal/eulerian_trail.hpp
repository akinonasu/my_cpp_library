#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

struct EulerianTrail {
    bool ok;
    std::vector<int> vertices;  // 頂点列。閉路では始点を最後にも含む。
    std::vector<int> edges;     // edges[i] で vertices[i] から vertices[i+1] に移動する。
};

// 有向・無向グラフで全辺を 1 回ずつ通る道を 1 つ復元する。多重辺・自己ループ可。
// 辺 ID は入力順。start = -1 は始点を自動選択。失敗なら ok = false で両列とも空。
// 辺がなければ指定した始点だけ（自動なら頂点 0、頂点もなければ空）で成功する。
// 頂点数 n と辺数 m の 2 倍は int に収まること。時間・追加空間 O(n+m)。
inline EulerianTrail eulerian_trail(int n, const std::vector<std::pair<int, int>>& edges,
                                    bool directed = false, int start = -1) {
    assert(n >= 0 && -1 <= start && start < n);
    int m = int(edges.size());
    if (n == 0) {
        assert(m == 0);
        return {true, {}, {}};
    }
    if (m == 0) return {true, {start == -1 ? 0 : start}, {}};

    std::vector<std::vector<std::pair<int, int>>> adj(n);
    std::vector<int> degree(n);  // 有向では出次数 - 入次数
    for (int i = 0; i < m; ++i) {
        auto [u, v] = edges[i];
        assert(0 <= u && u < n && 0 <= v && v < n);
        adj[u].emplace_back(v, i);
        if (!directed) adj[v].emplace_back(u, i);
        ++degree[u];
        degree[v] += directed ? -1 : 1;
    }
    int candidate = -1, count = 0;
    for (int v = 0; v < n; ++v) {
        if (directed && (degree[v] < -1 || degree[v] > 1)) return {};
        if (directed ? degree[v] == 1 : degree[v] % 2 == 1) {
            candidate = v;
            ++count;
        }
    }
    // 開いた道では有向なら次数差 +1 の頂点、無向なら奇数次数のどちらかから始める。
    if (count && count != (directed ? 1 : 2)) return {};
    if (start == -1) start = count ? candidate : edges[0].first;
    if (count && (directed ? start != candidate : degree[start] % 2 == 0)) return {};

    // Hierholzer 法。行き止まりから順に頂点と直前の辺を取り出す。
    std::vector<std::pair<int, int>> stack{{start, -1}};
    std::vector<char> used(m);
    EulerianTrail path{true, {}, {}};
    while (!stack.empty()) {
        auto [v, from] = stack.back();
        if (adj[v].empty()) {
            path.vertices.push_back(v);
            if (from != -1) path.edges.push_back(from);
            stack.pop_back();
        } else {
            auto [u, id] = adj[v].back();
            adj[v].pop_back();
            if (used[id]) continue;
            used[id] = true;
            stack.emplace_back(u, id);
        }
    }
    if (int(path.edges.size()) != m) return {};  // 始点から到達できない辺がある。
    std::reverse(path.vertices.begin(), path.vertices.end());
    std::reverse(path.edges.begin(), path.edges.end());
    return path;
}

// 隣接リスト版の辺 ID は頂点番号順・各行の記録順。無向辺は両方向に記録し、小さい端点側だけ数える。
// 無向の自己ループは同じ行に 2 回記録し、そのうち奇数回目の出現だけ数える。
inline EulerianTrail eulerian_trail(const std::vector<std::vector<int>>& g,
                                    bool directed = false, int start = -1) {
    std::vector<std::pair<int, int>> edges;
    for (int u = 0; u < int(g.size()); ++u) {
        int loops = 0;
        for (int v : g[u]) {
            assert(0 <= v && v < int(g.size()));
            if (directed || u < v || (u == v && ++loops % 2)) edges.emplace_back(u, v);
        }
        assert(loops % 2 == 0);
    }
    return eulerian_trail(int(g.size()), edges, directed, start);
}
