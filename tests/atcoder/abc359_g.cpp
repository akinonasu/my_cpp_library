#include "graph/parent_tree.hpp"
#include "graph/tree_dp.hpp"
#include "graph/virtual_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    std::vector<std::vector<int>> groups(n);
    for (int v = 0; v < n; ++v) {
        int a;
        std::cin >> a;
        groups[a - 1].push_back(v);
    }

    // 親配列から一度だけ木を構築し、値ごとに必要な頂点と分岐点だけを残す。
    Tree tree(tree_order(g).second);
    long ans = 0;
    for (const auto& vertices : groups) {
        int k = int(vertices.size());
        if (k < 2) continue;
        auto t = virtual_tree(tree, vertices);

        // 追加された分岐点は数えない。親への辺を通る組は、部分木の内外から 1 頂点ずつ選ぶ。
        std::vector<int> cnt(t.marked.begin(), t.marked.end());
        for (int i = int(t.vertex.size()) - 1; i > 0; --i) {
            ans += long(t.length[i]) * cnt[i] * (k - cnt[i]);
            cnt[t.parent[i]] += cnt[i];
        }
    }
    std::cout << ans << '\n';
}
