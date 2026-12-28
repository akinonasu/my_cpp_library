#include "graph/parent_tree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> edges(n - 1);
    std::vector<std::vector<int>> g(n);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    auto tree = Tree::from_graph(g);
    std::vector<long> diff(n);
    int q;
    std::cin >> q;
    while (q--) {
        int t, e;
        long x;
        std::cin >> t >> e >> x;
        auto [u, v] = edges[e - 1];
        if (t == 2) std::swap(u, v);
        if (tree.parent(u) == v) {
            // u は子側。部分木に加算する。
            diff[u] += x;
        } else {
            // u は親側。全体に加算し、v の部分木のみ打ち消す。
            diff[0] += x;
            diff[v] -= x;
        }
    }
    for (long x : tree.root_path_sums(std::move(diff))) std::cout << x << '\n';
}
