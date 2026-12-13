#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

// 指定頂点と同じ木にある指定頂点同士の LCA だけを残し、間の経路を圧縮する（補助木）。
// 重複指定は 1 頂点として扱い、指定が空なら結果も空。頂点は元の森の DFS 行きがけ順。
struct VirtualTree {
    std::vector<int> vertex;   // 補助木の添字から元の頂点番号への対応
    std::vector<int> parent;   // 補助木の添字で表した親。各根は -1
    std::vector<int> length;   // 親までの元の辺数。各根は 0
    std::vector<char> marked;  // 指定された頂点なら 1、追加した LCA なら 0
};

// 同じ森に何度も問い合わせる場合。graph/tree/parent_tree.hpp の Tree などを渡す。
// k 個の指定に対し、Tree では時間 O(k log(k+1) + k log(n+1))、追加空間 O(k)。
template <class T>
VirtualTree virtual_tree(const T& tree, const std::vector<int>& vertices) {
    auto before = [&](int u, int v) { return tree.tin(u) < tree.tin(v); };
    std::vector<int> keys = vertices;
    std::sort(keys.begin(), keys.end(), before);
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    VirtualTree res;
    res.vertex = keys;
    // 各分岐点は、DFS 順で隣り合う指定頂点のどれかの LCA になる。
    for (int i = 1; i < int(keys.size()); ++i) {
        int w = tree.lca(keys[i - 1], keys[i]);
        if (w != -1) res.vertex.push_back(w);
    }
    auto& a = res.vertex;
    std::sort(a.begin(), a.end(), before);
    a.erase(std::unique(a.begin(), a.end()), a.end());

    std::vector<int> stack;
    int j = 0;
    for (int i = 0; i < int(a.size()); ++i) {
        while (!stack.empty() && !tree.is_ancestor(a[stack.back()], a[i])) stack.pop_back();
        int p = stack.empty() ? -1 : stack.back();
        res.parent.push_back(p);
        res.length.push_back(p == -1 ? 0 : tree.depth(a[i]) - tree.depth(a[p]));
        res.marked.push_back(j < int(keys.size()) && keys[j] == a[i]);
        j += res.marked.back();
        stack.push_back(i);
    }
    return res;
}

// 1 回だけなら無向木（各辺を両方向に記録）の隣接リストから直接構築できる。
// 空の木では指定も空とする。時間 O(n+k)、追加空間 O(n)。再帰は使わない。
inline VirtualTree virtual_tree(const std::vector<std::vector<int>>& g,
                                const std::vector<int>& vertices, int root = 0) {
    int n = int(g.size());
    if (vertices.empty()) return {};
    assert(0 <= root && root < n);
    std::vector<char> marked(n);
    for (int v : vertices) {
        assert(0 <= v && v < n);
        marked[v] = 1;
    }
    std::vector<int> par(n, -1), depth(n), order, stack{root};
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        for (int v : g[u]) {
            assert(0 <= v && v < n);
            if (v == par[u]) continue;
            par[v] = u;
            depth[v] = depth[u] + 1;
            stack.push_back(v);
        }
    }
    assert(int(order.size()) == n);

    // 指定頂点を含む子部分木が 2 つ以上ある頂点が分岐点。
    std::vector<int> branches(n), nearest(n, -1);
    for (int i = n - 1; i > 0; --i) {
        int v = order[i];
        if (marked[v] || branches[v]) ++branches[par[v]];
    }
    VirtualTree res;
    for (int v : order) {
        int p = v == root ? -1 : nearest[par[v]];
        nearest[v] = p;
        if (!marked[v] && branches[v] < 2) continue;
        nearest[v] = int(res.vertex.size());
        res.vertex.push_back(v);
        res.parent.push_back(p);
        res.length.push_back(p == -1 ? 0 : depth[v] - depth[res.vertex[p]]);
        res.marked.push_back(marked[v]);
    }
    return res;
}
