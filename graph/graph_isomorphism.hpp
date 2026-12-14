#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 小規模な重みなしグラフの同型判定。頂点は [0, n)、隣接リストの順序は問わない。
// 有向辺は始点に 1 回、無向辺は両端に 1 回ずつ記録する。自己ループ・多重辺も可。
// 同型なら {true, p}（g の頂点 u に h の頂点 p[u] が対応）、非同型なら {false, {}}。
// 空グラフ同士は {true, {}}。辺の総数を m として最悪時間 O(m + n! × n^2)、追加空間 O(n^2)。
inline std::pair<bool, std::vector<int>> graph_isomorphism(
    const std::vector<std::vector<int>>& g, const std::vector<std::vector<int>>& h) {
    int n = int(g.size());
    if (int(h.size()) != n) return {false, {}};

    auto build = [n](const std::vector<std::vector<int>>& graph) {
        std::vector<std::vector<int>> adj(n, std::vector<int>(n));
        std::vector<int> in(n);
        for (int u = 0; u < n; ++u) {
            for (int v : graph[u]) {
                assert(0 <= v && v < n);
                ++adj[u][v];
                ++in[v];
            }
        }
        return std::pair{std::move(adj), std::move(in)};
    };
    auto [a, in_g] = build(g);
    auto [b, in_h] = build(h);

    // 入次数・出次数・自己ループ数が一致する頂点だけを候補にする。
    std::vector<std::vector<int>> cand(n);
    std::vector<int> count(n), p(n, -1);
    for (int u = 0; u < n; ++u) {
        for (int v = 0; v < n; ++v) {
            if (in_g[u] == in_h[v] && g[u].size() == h[v].size() && a[u][u] == b[v][v]) {
                cand[u].push_back(v);
            }
        }
        count[u] = int(cand[u].size());
    }

    // h で v と w だけを入れ替えても、すべての辺の本数が変わらないか。
    auto interchangeable = [&](int v, int w) {
        if (b[v][v] != b[w][w] || b[v][w] != b[w][v]) return false;
        for (int x = 0; x < n; ++x) {
            if (x == v || x == w) continue;
            if (b[v][x] != b[w][x] || b[x][v] != b[x][w]) return false;
        }
        return true;
    };

    auto dfs = [&](this auto&& self, const std::vector<int>& size) -> bool {
        // 未対応の頂点のうち、残りの候補が最も少ないものを選ぶ。
        int u = -1;
        for (int x = 0; x < n; ++x) {
            if (p[x] != -1) continue;
            if (size[x] == 0) return false;
            if (u == -1 || size[x] < size[u]) u = x;
        }
        if (u == -1) return true;

        for (int i = 0; i < size[u]; ++i) {
            int v = cand[u][i];
            // 試した候補と入れ替えられるなら、その探索結果も同じ。
            auto same = [&](int w) { return interchangeable(v, w); };
            if (std::any_of(cand[u].begin(), cand[u].begin() + i, same)) continue;
            p[u] = v;
            // 各候補列の先頭 size[x] 個だけを並べ替える。戻るときは元の長さで再利用できる。
            auto next = size;
            for (int x = 0; x < n; ++x) {
                if (p[x] != -1) continue;
                auto first = cand[x].begin();
                auto end = std::partition(first, first + size[x], [&](int y) {
                    return y != v && a[u][x] == b[v][y] && a[x][u] == b[y][v];
                });
                next[x] = int(end - first);
            }
            if (self(next)) return true;
            p[u] = -1;
        }
        return false;
    };
    if (!dfs(count)) return {false, {}};
    return {true, std::move(p)};
}

// 同じ入力形式・計算量で、同型かどうかだけを返す。
inline bool is_isomorphic(const std::vector<std::vector<int>>& g, const std::vector<std::vector<int>>& h) {
    return graph_isomorphism(g, h).first;
}
