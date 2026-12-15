#pragma once
#include <algorithm>
#include <cassert>
#include <set>
#include <vector>

// 無向グラフ（各辺を両端に記録）の木幅が 2 以下なら最小幅の木分解を返す。自己辺と多重辺の重複は無視する。
// bags[i] は消去順で i 番目の頂点と、その時点の隣接頂点。parent[i] > i で、最後の根だけ -1。
// 木幅が 3 以上なら幅 -1、空グラフなら幅 0 とし、どちらも配列は空。時間 O((n+m) log(n+2))、追加空間 O(n+m)。
struct TreeDecompositionWidth2 {
    int width;
    std::vector<std::vector<int>> bags;
    std::vector<int> parent;
};

inline TreeDecompositionWidth2 tree_decomposition_width_2(const std::vector<std::vector<int>>& g) {
    int n = int(g.size());
    std::vector<std::set<int>> adj(n);
    for (int v = 0; v < n; ++v) {
        for (int u : g[v]) {
            assert(0 <= u && u < n);
            if (v != u) adj[v].insert(u);
        }
    }

    // 森なら幅 1 以下で済むよう、先に孤立点と葉を全て取り除く。頂点が残れば閉路があり木幅は 2 以上。
    std::vector<int> order, rank(n, -1);
    int head = 0;
    for (int limit = 1; limit <= 2; ++limit) {
        auto enqueue = [&](int v) {
            if (rank[v] != -1 || int(adj[v].size()) > limit) return;
            rank[v] = int(order.size());
            order.push_back(v);
        };
        for (int v = 0; v < n; ++v) enqueue(v);
        while (head < int(order.size())) {
            int v = order[head++];
            // 次数 2 の頂点を消して両隣を結ぶ操作は辺縮約と同じ。木幅も各頂点の次数も増えない。
            if (adj[v].size() == 2) {
                int x = *adj[v].begin(), y = *adj[v].rbegin();
                adj[x].insert(y);
                adj[y].insert(x);
            }
            for (int u : adj[v]) {
                adj[u].erase(v);
                enqueue(u);
            }
        }
    }
    // 空でない木幅 2 以下のグラフには必ず次数 2 以下の頂点がある。
    if (int(order.size()) != n) return {-1, {}, {}};

    TreeDecompositionWidth2 result{0, {}, {}};
    result.bags.reserve(n);
    result.parent.reserve(n);
    for (int i = 0; i < n; ++i) {
        int v = order[i];
        result.width = std::max(result.width, int(adj[v].size()));
        auto& bag = result.bags.emplace_back();
        bag.reserve(1 + adj[v].size());
        bag.push_back(v);
        // 両隣には辺があるので、先に消す側のバッグは両方を含む。成分の末尾は次のバッグへつなぐ。
        int p = n;
        for (int u : adj[v]) {
            bag.push_back(u);
            p = std::min(p, rank[u]);
        }
        if (p == n && i + 1 < n) p = i + 1;
        result.parent.push_back(p == n ? -1 : p);
    }
    return result;
}
