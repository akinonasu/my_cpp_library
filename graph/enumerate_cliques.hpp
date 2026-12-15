#pragma once
#include <utility>
#include <vector>

// 単純無向グラフ（各辺を両向きに格納）の空でない各クリークについて f(clique) を 1 回呼ぶ。
// 頂点は (次数, 頂点番号) の昇順。clique の参照は呼び出し中だけ有効。
// 非空クリーク数を K として、f を除き時間 O(n + m + K√m)、追加空間 O(n + m)。
template <class F>
void enumerate_cliques(const std::vector<std::vector<int>>& g, F f) {
    int n = int(g.size());
    // 小さい方から辺を張ると各頂点の出次数は O(√m)。
    std::vector<std::vector<int>> out(n);
    for (int v = 0; v < n; ++v) {
        for (int u : g[v]) {
            if (std::pair{g[v].size(), v} < std::pair{g[u].size(), u}) out[v].push_back(u);
        }
    }

    std::vector<int> clique, count(n);
    auto dfs = [&](auto& self, int v) -> void {
        clique.push_back(v);
        f(std::as_const(clique));

        // 選んだ全頂点から辺が入る頂点だけを末尾に追加できる。
        for (int u : out[v]) ++count[u];
        for (int u : out[v]) {
            if (count[u] == int(clique.size())) self(self, u);
        }
        for (int u : out[v]) --count[u];
        clique.pop_back();
    };
    for (int v = 0; v < n; ++v) dfs(dfs, v);
}
