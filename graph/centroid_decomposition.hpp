#pragma once
#include <cassert>
#include <utility>
#include <vector>

// 無向森の各木を重心分解する。各辺は両方向に記録し、閉路・多重辺・自己ループは不可。
// 空の森なら各配列も空。時間 O(n log(n+1))、追加空間 O(n)。再帰は使わない。
struct CentroidDecomposition {
    std::vector<int> parent;          // 重心木での親。各根は -1
    std::vector<int> depth;           // 重心木での深さ。各根は 0
    std::vector<int> component_size;  // 自分を重心に選んだ時点の連結成分の頂点数
};

inline CentroidDecomposition centroid_decomposition(const std::vector<std::vector<int>>& g) {
    int n = int(g.size());
    CentroidDecomposition res;
    res.parent.resize(n);
    res.depth.assign(n, -1);
    res.component_size.resize(n);

    std::vector<int> par(n), size(n), order;
    std::vector<std::pair<int, int>> tasks;
    for (int s = 0; s < n; ++s) {
        if (res.depth[s] != -1) continue;
        tasks.emplace_back(s, -1);
        while (!tasks.empty()) {
            auto [root, p] = tasks.back();
            tasks.pop_back();
            // 選択済みの重心を除いて現在の成分を走査する。
            order.clear();
            order.push_back(root);
            par[root] = -1;
            for (int i = 0; i < int(order.size()); ++i) {
                int u = order[i];
                size[u] = 1;
                for (int v : g[u]) {
                    assert(0 <= v && v < n);
                    if (v == par[u] || res.depth[v] != -1) continue;
                    par[v] = u;
                    order.push_back(v);
                }
            }

            // 子から集計し、初めて全体の半分を超えた頂点が重心。
            // 子側はすべて半分以下で、親側も半分未満になる。
            int m = int(order.size());
            for (int i = m - 1; i >= 0; --i) {
                int u = order[i];
                if (size[u] <= m / 2) {
                    size[par[u]] += size[u];
                    continue;
                }
                res.parent[u] = p;
                res.depth[u] = p == -1 ? 0 : res.depth[p] + 1;
                res.component_size[u] = m;
                for (int v : g[u])
                    if (res.depth[v] == -1) tasks.emplace_back(v, u);
                break;
            }
        }
    }
    return res;
}
