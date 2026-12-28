#include "graph/parent_tree.hpp"

#include <iostream>
#include <utility>
#include <vector>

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
    auto tree = Tree::from_graph(g);
    std::vector<long> diff(n);
    while (q--) {
        int p, x;
        std::cin >> p >> x;
        diff[p - 1] += x;
    }
    // 各部分木への加算を、根から各頂点までの和に直す。
    auto ans = tree.root_path_sums(std::move(diff));
    for (int i = 0; i < n; ++i) std::cout << ans[i] << (i + 1 == n ? '\n' : ' ');
}
