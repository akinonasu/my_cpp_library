#pragma once
#include <cassert>
#include <utility>
#include <vector>

// 無向グラフを 2 色に塗り分ける。頂点は [0, n)、各辺を隣接リストに両方向で記録する。
// 成功時は {true, color} を返す。各連結成分の最小番号の頂点を 0 とし、隣り合う頂点を 0 と 1 に塗る。
// 空グラフは {true, {}}。奇閉路（自己ループを含む）があれば {false, {}}。多重辺も扱える。
// 時間 O(n + m)、追加空間 O(n)。
inline std::pair<bool, std::vector<int>> bipartite_coloring(const std::vector<std::vector<int>>& g) {
    int n = int(g.size());
    std::vector<int> color(n, -1), stack;
    for (int root = 0; root < n; ++root) {
        if (color[root] != -1) continue;
        color[root] = 0;
        stack.push_back(root);
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            for (int v : g[u]) {
                assert(0 <= v && v < n);
                if (color[v] == color[u]) return {false, {}};
                if (color[v] != -1) continue;
                color[v] = 1 - color[u];
                stack.push_back(v);
            }
        }
    }
    return {true, std::move(color)};
}
