#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 無向グラフの橋・関節点・橋をすべて除いた後の連結成分を非再帰 DFS で求める。
// 各辺を両端に 1 回ずつ記録する。非連結・自己ループ・多重辺も可。空なら全配列が空。
// 時間 O(n+m)、追加空間 O(n)。
struct LowLinkResult {
    std::vector<int> ord, low;
    std::vector<std::pair<int, int>> bridges;  // 各辺は {小さい頂点, 大きい頂点}
    std::vector<int> articulation_points;      // 昇順
    std::vector<int> component;                // 二重辺連結成分の ID（0 始まり）

    // 各成分を 1 頂点、各橋を 1 辺とする無向森。孤立成分も残す。
    // 元の頂点数 n・橋数 b に対し時間 O(n+b)、返り値の空間 O(成分数+b)。
    std::vector<std::vector<int>> bridge_forest() const {
        if (component.empty()) return {};
        int k = *std::max_element(component.begin(), component.end()) + 1;
        std::vector<std::vector<int>> forest(k);
        for (auto [u, v] : bridges) {
            int a = component[u], b = component[v];
            forest[a].push_back(b);
            forest[b].push_back(a);
        }
        return forest;
    }
};

inline LowLinkResult lowlink(const std::vector<std::vector<int>>& g) {
    int n = int(g.size());
    LowLinkResult res;
    res.ord.assign(n, -1);
    res.low.resize(n);
    std::vector<int> parent(n, -1), next(n), children(n), order, stack;
    std::vector<char> skipped(n), cut(n);
    auto visit = [&](int v) {
        res.ord[v] = res.low[v] = int(order.size());
        order.push_back(v);
        stack.push_back(v);
    };
    for (int s = 0; s < n; ++s) {
        if (res.ord[s] != -1) continue;
        visit(s);
        while (!stack.empty()) {
            int v = stack.back();
            if (next[v] < int(g[v].size())) {
                int u = g[v][next[v]++];
                assert(0 <= u && u < n);
                // 親への辺は 1 本だけ飛ばし、2 本目以降は後退辺として扱う。
                if (u == parent[v] && !skipped[v]) {
                    skipped[v] = true;
                } else if (res.ord[u] == -1) {
                    ++children[v];
                    parent[u] = v;
                    visit(u);
                } else {
                    res.low[v] = std::min(res.low[v], res.ord[u]);
                }
                continue;
            }

            stack.pop_back();
            int p = parent[v];
            if (p == -1) {
                cut[v] = children[v] >= 2;
                continue;
            }
            res.low[p] = std::min(res.low[p], res.low[v]);
            if (res.low[v] > res.ord[p]) res.bridges.push_back(std::minmax(p, v));
            if (parent[p] != -1 && res.low[v] >= res.ord[p]) cut[p] = true;
        }
    }
    for (int v = 0; v < n; ++v) {
        if (cut[v]) res.articulation_points.push_back(v);
    }
    res.component.resize(n);
    int count = 0;
    for (int v : order) {
        int p = parent[v];
        if (p == -1 || res.low[v] > res.ord[p]) res.component[v] = count++;
        else res.component[v] = res.component[p];
    }
    return res;
}
