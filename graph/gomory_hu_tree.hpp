#pragma once
#include <cassert>
#include <utility>
#include <vector>
#include "max_flow.hpp"

// 無向グラフの Gomory–Hu 木を双方向の隣接リストで返す。空なら空、非連結なら成分間の重みは 0。
// 異なる 2 点間の木上のパスで最小の辺重みが最小カット値。その最小辺を 1 本切った分割が元のグラフの最小カット。
// 非負容量の辺を両向きに 1 本ずつ入れる。多重辺・自己ループ可。n, 4m は int、各点対の最小カット値は long に収まること。
// 最大流を n-1 回計算し、時間 O(n^3 m + n^2)、追加空間 O(n+m)。
inline std::vector<std::vector<std::pair<int, long>>> gomory_hu_tree(const std::vector<std::vector<std::pair<int, long>>>& g) {
    int n = int(g.size());
    std::vector<int> parent(n);
    std::vector<long> weight(n);
    for (int s = 1; s < n; ++s) {
        int t = parent[s];
        MaxFlow flow(g);
        long cut = flow.flow(s, t);
        auto side = flow.min_cut(s);
        assert(!side[t]);

        // t から s 側に出る枝を部分木ごと移す。分割も復元できるよう、処理済みの兄弟も対象とする。
        for (int v = 1; v < n; ++v) {
            if (v != s && parent[v] == t && side[v]) parent[v] = s;
        }
        if (t != 0 && side[parent[t]]) {
            // t の親も s 側なら、親の枝が表していた分割を保ったまま s と t の上下を入れ替える。
            parent[s] = parent[t];
            weight[s] = weight[t];
            parent[t] = s;
            weight[t] = cut;
        } else {
            weight[s] = cut;
        }
    }

    std::vector<std::vector<std::pair<int, long>>> tree(n);
    for (int v = 1; v < n; ++v) {
        tree[v].emplace_back(parent[v], weight[v]);
        tree[parent[v]].emplace_back(v, weight[v]);
    }
    return tree;
}
