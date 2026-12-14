#include "graph/bipartite_matching.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int l, r, m;
    std::cin >> l >> r >> m;
    std::vector<std::vector<int>> g(l);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        g[u].push_back(v);
    }

    std::vector<bool> matched(l), seen(r);
    std::vector<int> mate(r, -1), ans;
    for (auto [u, v] : bipartite_matching(g, r)) {
        matched[u] = true;
        mate[v] = u;
    }

    // 未マッチの左頂点から交互路をたどる。最大マッチングなので到達する右頂点は必ずマッチ済み。
    for (int u = 0; u < l; ++u) {
        if (!matched[u]) ans.push_back(u);
    }
    for (int i = 0; i < int(ans.size()); ++i) {
        for (int v : g[ans[i]]) {
            if (seen[v]) continue;
            seen[v] = true;
            ans.push_back(mate[v]);
        }
    }

    // 到達した左頂点と到達しなかった右頂点が最大独立集合。出力時は右の番号を l だけずらす。
    for (int v = 0; v < r; ++v) {
        if (!seen[v]) ans.push_back(l + v);
    }
    std::cout << ans.size() << '\n';
    for (int i = 0; i < int(ans.size()); ++i) std::cout << (i ? " " : "") << ans[i];
    std::cout << '\n';
}
