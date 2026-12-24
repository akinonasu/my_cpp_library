#include "graph/parent_tree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    std::vector<std::pair<int, int>> edges(n - 1);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    auto tree = Tree::from_graph(g);

    // 辺を切って親側が大きければ、全体に加算して子の部分木だけ打ち消す。
    std::vector<long> diff(n);
    for (int i = 0; i < n - 1; ++i) {
        auto [u, v] = edges[i];
        int child = tree.parent(u) == v ? u : v;
        if (tree.subtree_size(child) > n / 2) {
            diff[child] += i + 1;
        } else {
            diff[0] += i + 1;
            diff[child] -= i + 1;
        }
    }

    // 根から各頂点までの差分の和を求める。全体で時間・空間 O(N)。
    auto ans = tree.root_path_sums(std::move(diff));
    for (int v = 0; v < n; ++v) std::cout << ans[v] << (v + 1 == n ? '\n' : ' ');
}
