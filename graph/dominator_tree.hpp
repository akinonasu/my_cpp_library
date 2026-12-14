#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>

// 有向グラフの支配木。始点 s から v への全経路に現れる v 以外の最後の頂点を親とする。
// s の親は s、到達不能な頂点の親は -1。空グラフなら空配列。自己ループ・多重辺も可。
// n 頂点 m 辺（ともに int に収まること）。時間 O((n+m) log(n+2))、追加空間 O(n+m)。
// Lengauer–Tarjan 法。DFS と経路圧縮をともに非再帰で行う。
inline std::vector<int> dominator_tree(const std::vector<std::vector<int>>& g, int s) {
    int n = int(g.size());
    if (!n) return {};
    assert(0 <= s && s < n);
    std::vector<int> order{s}, rank(n, -1), parent(n, -1), next(n), stack{s};
    std::vector<std::vector<int>> pred(n), bucket(n);
    rank[s] = 0;
    while (!stack.empty()) {
        int u = stack.back();
        if (next[u] == int(g[u].size())) {
            stack.pop_back();
            continue;
        }
        int v = g[u][next[u]++];
        assert(0 <= v && v < n);
        pred[v].push_back(u);
        if (rank[v] != -1) continue;
        rank[v] = int(order.size());
        parent[v] = u;
        order.push_back(v);
        stack.push_back(v);
    }

    // semi は半支配点の DFS 順位。eval(v) は連結済みの祖先パスで、
    // 根を除き semi が最小の頂点を返す。未連結なら v 自身を返す。
    std::vector<int> semi = rank, label(n), ancestor(n, -1), idom(n, -1);
    std::iota(label.begin(), label.end(), 0);
    auto eval = [&](int v) {
        int u = v;
        while (ancestor[u] != -1 && ancestor[ancestor[u]] != -1) {
            stack.push_back(u);
            u = ancestor[u];
        }
        while (!stack.empty()) {
            int x = stack.back();
            stack.pop_back();
            int p = ancestor[x];
            if (semi[label[p]] < semi[label[x]]) label[x] = label[p];
            ancestor[x] = ancestor[p];
        }
        return label[v];
    };

    for (int i = int(order.size()) - 1; i > 0; --i) {
        int v = order[i], p = parent[v];
        for (int u : pred[v]) semi[v] = std::min(semi[v], semi[eval(u)]);
        bucket[order[semi[v]]].push_back(v);
        ancestor[v] = p;
        // 半支配点が p の頂点を、p までのパスがつながった段階で処理する。
        for (int w : bucket[p]) {
            int u = eval(w);
            idom[w] = semi[u] < semi[w] ? u : p;
        }
        bucket[p].clear();
    }
    idom[s] = s;
    for (int v : order) {
        if (idom[v] != order[semi[v]]) idom[v] = idom[idom[v]];
    }
    return idom;
}
