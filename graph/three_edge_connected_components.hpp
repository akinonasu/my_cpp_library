#pragma once
#include <cassert>
#include <numeric>
#include <vector>
#include "../data_structure/unionfind/unionfind.hpp"

// 無向グラフの三辺連結成分。任意の 2 辺以下を消しても連結な頂点をまとめる。
// 各辺を両方向に記録する。多重辺・自己ループ・非連結も可。空なら空配列。
// 各成分内は頂点番号の昇順。時間 O((n+m) α(n))、追加空間 O(n+m)。
inline std::vector<std::vector<int>> three_edge_connected_components(const std::vector<std::vector<int>>& g) {
    int n = int(g.size());
    std::vector<int> order, ord(n, -1), parent(n, -1), cursor(n), cut(n), high(n, -1);
    UnionFind painted(n);
    std::vector<int> highest(n);
    std::iota(highest.begin(), highest.end(), 0);

    // cut[v] は v の部分木から外に出る辺数（親への木辺を含む）。
    // high[v] はそのうち後退辺の上端で最も深いものの DFS 順。
    for (int s = 0; s < n; ++s) {
        if (ord[s] != -1) continue;
        ord[s] = int(order.size());
        order.push_back(s);
        for (int v = s; v != -1;) {
            if (cursor[v] == int(g[v].size())) {
                if (parent[v] != -1) cut[parent[v]] += cut[v];
                v = parent[v];
                continue;
            }
            int u = g[v][cursor[v]++];
            assert(0 <= u && u < n);
            if (ord[u] == -1) {
                parent[u] = v;
                ord[u] = int(order.size());
                order.push_back(u);
                v = u;
            } else if (ord[u] < ord[v]) {
                // 子孫側からは木辺も含めて 1 本ずつ数える。
                ++cut[v];
                --cut[u];
            } else if (ord[u] > ord[v]) {
                // 祖先側から既訪問の子孫へ向かう辺は必ず後退辺。
                // 深い上端から順にパスを塗り、確定した木辺は次回から飛ばす。
                int x = highest[painted.leader(u)];
                while (ord[x] > ord[v]) {
                    high[x] = ord[v];
                    int p = parent[x], y = highest[painted.leader(p)];
                    painted.merge(x, p);
                    highest[painted.leader(x)] = y;
                    x = y;
                }
            }
        }
    }

    // 木辺 2 本が切断対をなすのは、そこを覆う後退辺集合が同じとき。
    // 同じ本数の直近の祖先 u を探し、全ての後退辺が u より上に届くか調べる。
    std::vector<int> last, previous(n), top(n), bottom(n, -1);
    int p = -1;
    for (int v : order) {
        while (p != parent[v]) {
            if (cut[p] >= 3) last[cut[p]] = previous[p];
            p = parent[p];
        }
        p = v;
        if (cut[v] < 3) continue; // 橋、または後退辺 1 本と切断対になる木辺
        if (cut[v] >= int(last.size())) last.resize(cut[v] + 1, -1);
        int u = last[cut[v]];
        previous[v] = u;
        last[cut[v]] = v;
        top[v] = u != -1 && high[v] < ord[u] ? top[u] : v;
        bottom[top[v]] = v;
    }

    // 同じ集合の木辺は 1 本のパス上に並ぶ。途中の区間は切断対で分かれ、
    // 一番上の親と一番下の子だけが外側でつながる。木辺 1 本の組も同様。
    UnionFind components(n);
    for (int v = 0; v < n; ++v) {
        if (bottom[v] != -1) components.merge(parent[v], bottom[v]);
    }
    return components.groups();
}
