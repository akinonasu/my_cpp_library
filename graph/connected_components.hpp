#pragma once
#include <cassert>
#include <vector>

// 無向グラフの連結成分 ID。各辺を両方向に記録する。各成分の最小頂点の昇順に 0 から付番する。
// 空なら空配列。自己ループ・多重辺も可。時間 O(n+m)、追加空間 O(n)。
inline std::vector<int> connected_component_ids(const std::vector<std::vector<int>>& g) {
    int n = int(g.size()), count = 0;
    std::vector<int> id(n, -1), stack;
    for (int s = 0; s < n; ++s) {
        if (id[s] != -1) continue;
        id[s] = count++;
        stack.push_back(s);
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (int u : g[v]) {
                assert(0 <= u && u < n);
                if (id[u] != -1) continue;
                id[u] = id[v];
                stack.push_back(u);
            }
        }
    }
    return id;
}

// 同じ条件で成分ごとの頂点列を返す。各列は昇順。時間 O(n+m)、追加空間 O(n)。
inline std::vector<std::vector<int>> connected_components(const std::vector<std::vector<int>>& g) {
    auto id = connected_component_ids(g);
    std::vector<std::vector<int>> groups;
    for (int v = 0; v < int(id.size()); ++v) {
        if (id[v] == int(groups.size())) groups.emplace_back();
        groups[id[v]].push_back(v);
    }
    return groups;
}
