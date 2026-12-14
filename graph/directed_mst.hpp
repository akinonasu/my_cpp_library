#pragma once
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>
#include "../data_structure/unionfind/unionfind.hpp"

// 根から全頂点へ到達する有向全域木の最小コストと各頂点の親を返す。
// 採用辺は g[parent[v]][edge_index[v]]。根の親は根自身、根の辺番号は -1。
// 空グラフ・到達不能なら {0, {}, {}}。負辺・多重辺・自己ループ可。
// g[u] は {行き先, 重み} の列。頂点数 n・辺数 m は int に収まること。
// 時間 O((n+m) log(n+m+2))、追加空間 O(n+m)。重みの計算は 128 bit。
struct DirectedMst {
    __int128_t cost;
    std::vector<int> parent, edge_index;
};

inline DirectedMst directed_mst(const std::vector<std::vector<std::pair<int, long>>>& g, int root) {
    int n = int(g.size());
    if (!n) return {};
    assert(0 <= root && root < n);

    // 各成分の入辺を一括加算可能な左偏ヒープで持つ。右の枝の深さは対数以下。
    struct Node {
        __int128_t cost, lazy;
        int from, to, index;
        int left = -1, right = -1, rank = 1;
    };
    std::vector<Node> nodes;
    auto add = [&](int e, __int128_t delta) {
        if (e == -1) return;
        nodes[e].cost += delta;
        nodes[e].lazy += delta;
    };
    auto meld = [&](auto&& self, int a, int b) -> int {
        if (a == -1) return b;
        if (b == -1) return a;
        if (nodes[a].cost > nodes[b].cost) std::swap(a, b);
        auto& t = nodes[a];
        add(t.left, t.lazy);
        add(t.right, t.lazy);
        t.lazy = 0;
        t.right = self(self, t.right, b);
        if (t.left == -1 || nodes[t.left].rank < nodes[t.right].rank) std::swap(t.left, t.right);
        t.rank = t.right == -1 ? 1 : nodes[t.right].rank + 1;
        return a;
    };
    std::vector<int> heap(n, -1);
    for (int u = 0; u < n; ++u) {
        for (int j = 0; j < int(g[u].size()); ++j) {
            auto [v, cost] = g[u][j];
            assert(0 <= v && v < n);
            if (u == v || v == root) continue;
            nodes.push_back({cost, 0, u, v, j});
            heap[v] = meld(meld, heap[v], int(nodes.size()) - 1);
        }
    }

    struct Cycle {
        int time, leader, first;
    };
    UndoUnionFind uf(n);
    std::vector<int> seen(n, -1), in(n, -1), path;
    std::vector<Cycle> cycles;
    std::vector<std::pair<int, int>> saved;
    seen[root] = -2;
    for (int s = 0; s < n; ++s) {
        path.clear();
        int v = uf.leader(s);
        while (seen[v] == -1) {
            // 内部辺を捨て、最安の入辺の重みを他の候補から引く。
            int e = heap[v];
            if (e == -1) return {};
            const auto& t = nodes[e];
            int u = uf.leader(t.from);
            add(t.left, t.lazy);
            add(t.right, t.lazy);
            heap[v] = meld(meld, t.left, t.right);
            if (u == v) continue;
            add(heap[v], -t.cost);
            in[v] = e;
            seen[v] = s;
            path.push_back(v);
            v = u;
            if (seen[v] != s) continue;

            // この探索で再訪した成分までが閉路。入辺と併合前の時刻を保存して縮約する。
            int time = uf.time(), first = int(saved.size()), h = -1;
            while (true) {
                int x = path.back();
                path.pop_back();
                saved.emplace_back(x, in[x]);
                h = meld(meld, h, heap[x]);
                if (x == v) break;
                uf.merge(v, x);
            }
            v = uf.leader(v);
            heap[v] = h;
            seen[v] = -1;
            cycles.push_back({time, v, first});
        }
    }

    // 縮約を逆順に解き、外から入る辺の終点を含む成分だけ入辺を置き換える。
    while (!cycles.empty()) {
        auto [time, v, first] = cycles.back();
        cycles.pop_back();
        int e = in[v];
        uf.rollback(time);
        while (int(saved.size()) > first) {
            auto [x, id] = saved.back();
            saved.pop_back();
            in[x] = id;
        }
        in[uf.leader(nodes[e].to)] = e;
    }
    DirectedMst ans{0, std::vector<int>(n, root), std::vector<int>(n, -1)};
    for (int v = 0; v < n; ++v) {
        if (v == root) continue;
        const auto& t = nodes[in[v]];
        ans.parent[v] = t.from;
        ans.edge_index[v] = t.index;
        ans.cost += g[t.from][t.index].second;
    }
    return ans;
}
