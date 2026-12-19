#include <algorithm>
#include <iostream>
#include <vector>

#include "graph/centroid_decomposition.hpp"
#include "graph/parent_tree.hpp"
#include "graph/tree_dp.hpp"

// Codeforces 342E: https://codeforces.com/problemset/problem/342/E
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    const Tree tree(tree_order(g).second);
    const auto cd = centroid_decomposition(g);
    std::vector<int> best(n, n);
    auto paint_red = [&](int v) {
        // 赤頂点から重心木の祖先までの最短距離を更新する。
        for (int c = v; c != -1; c = cd.parent[c]) {
            best[c] = std::min(best[c], tree.dist(v, c));
        }
    };
    paint_red(0);

    while (q--) {
        int t, v;
        std::cin >> t >> v;
        --v;
        if (t == 1) {
            paint_red(v);
        } else {
            int ans = n;
            // v と最寄りの赤頂点を分けた重心では、元の木の経路を遠回りしない。
            for (int c = v; c != -1; c = cd.parent[c]) {
                ans = std::min(ans, tree.dist(v, c) + best[c]);
            }
            std::cout << ans << '\n';
        }
    }
}
