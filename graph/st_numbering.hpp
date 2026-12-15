#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 無向グラフの st 番号付けを {true, 順位 p} で返す。不可能なら {false, {}}。
// p[s]=0, p[t]=n-1。辺を順位の昇順に向けると全頂点がいずれかの s→t パス上にある。
// s != t、各辺を両端に記録する。多重辺可、辺 st は不要。時間 O(n+m)、追加空間 O(n)。
inline std::pair<bool, std::vector<int>> st_numbering(const std::vector<std::vector<int>>& g, int s, int t) {
    int n = int(g.size());
    assert(0 <= s && s < n && 0 <= t && t < n && s != t);

    // 仮想辺 s→t から DFS を始める。s を除いた残りが t からすべて訪問できる必要がある。
    std::vector<int> order{s, t}, ord(n, -1), low(n), parent(n), cursor(n);
    ord[s] = 0;
    ord[t] = low[t] = 1;
    parent[t] = s;
    for (int v = t; v != s;) {
        if (cursor[v] < int(g[v].size())) {
            int u = g[v][cursor[v]++];
            assert(0 <= u && u < n);
            if (ord[u] == -1) {
                parent[u] = v;
                ord[u] = low[u] = int(order.size());
                order.push_back(u);
                v = u;
            } else {
                low[v] = std::min(low[v], ord[u]);
            }
        } else {
            int p = parent[v];
            // 親より上に戻れなければ親が関節点。厳密な比較なので親への辺も数えてよい。
            if (v != t && low[v] >= ord[p]) return {false, {}};
            low[p] = std::min(low[p], low[v]);
            v = p;
        }
    }
    if (int(order.size()) != n || low[t] != 0) return {false, {}};

    // 双方向リストを s,t から始め、親から見て low の指す祖先の側に挿入する。
    // positive[a] は祖先 a から探索中の子が a より前に置かれたことを表す。
    std::vector<int> prev(n), next(n), rank(n);
    std::vector<char> positive(n);
    next[s] = t;
    prev[t] = s;
    for (int i = 2; i < n; ++i) {
        int v = order[i], p = parent[v];
        bool after = positive[order[low[v]]];
        int l = after ? p : prev[p], r = next[l];
        next[l] = prev[r] = v;
        prev[v] = l;
        next[v] = r;
        positive[p] = !after;
    }
    for (int v = s, i = 0; v != t; v = next[v]) rank[v] = i++;
    rank[t] = n - 1;
    return {true, std::move(rank)};
}
