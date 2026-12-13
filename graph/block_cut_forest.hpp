#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

// 無向グラフの頂点二重連結成分（ブロック）と、元の頂点とブロックを結ぶ森。
// 各辺を両端に記録する。自己ループは無視し、多重辺も可。橋は 2 頂点、孤立点は 1 頂点のブロック。
// 空なら全配列が空。森の頂点数・各隣接リスト長が int に収まること。時間 O(n+m)、追加空間 O(n)。
struct BlockCutForest {
    std::vector<std::vector<int>> blocks;  // ブロックごとの元の頂点番号
    std::vector<std::vector<int>> forest;  // [0, n) は元の頂点、n+i は blocks[i]
    std::vector<int> articulation_points;   // 複数のブロックに属す頂点（昇順）
};

inline BlockCutForest block_cut_forest(const std::vector<std::vector<int>>& g) {
    int n = int(g.size()), timer = 0;
    BlockCutForest res;
    std::vector<int> ord(n, -1), low(n), parent(n, -1), next(n), path, pending;
    std::vector<char> skipped(n);
    auto visit = [&](int v) {
        ord[v] = low[v] = timer++;
        path.push_back(v);
        pending.push_back(v);
    };
    for (int root = 0; root < n; ++root) {
        if (ord[root] != -1) continue;
        visit(root);
        while (!path.empty()) {
            int v = path.back();
            if (next[v] < int(g[v].size())) {
                int u = g[v][next[v]++];
                assert(0 <= u && u < n);
                if (ord[u] == -1) {
                    parent[u] = v;
                    visit(u);
                } else if (parent[v] == u && !skipped[v]) {
                    skipped[v] = true;  // 親へ戻る辺は 1 本だけ除く。
                } else {
                    low[v] = std::min(low[v], ord[u]);
                }
                continue;
            }

            path.pop_back();
            int p = parent[v];
            if (p == -1) {
                if (timer == ord[v] + 1) res.blocks.push_back({v});
                pending.pop_back();
                continue;
            }
            low[p] = std::min(low[p], low[v]);
            if (low[v] < ord[p]) continue;

            // p より上には戻れない。未確定の頂点を v まで取り出し、p は次のブロック用に残す。
            auto& block = res.blocks.emplace_back();
            block.push_back(p);
            do {
                block.push_back(pending.back());
                pending.pop_back();
            } while (block.back() != v);
        }
    }

    res.forest.resize(n + int(res.blocks.size()));
    for (int i = 0; i < int(res.blocks.size()); ++i) {
        for (int v : res.blocks[i]) {
            res.forest[v].push_back(n + i);
            res.forest[n + i].push_back(v);
        }
    }
    for (int v = 0; v < n; ++v)
        if (res.forest[v].size() >= 2) res.articulation_points.push_back(v);
    return res;
}
