#include "algorithm/plane_sweap.hpp"
#include "graph/parent_tree.hpp"

#include <iostream>
#include <vector>

struct ColorStats {
    long count = 0, length = 0;

    ColorStats& operator+=(ColorStats other) {
        count += other.count;
        length += other.length;
        return *this;
    }
    ColorStats operator-() const { return {-count, -length}; }
    ColorStats operator+(ColorStats other) const { return {count + other.count, length + other.length}; }
    ColorStats operator-(ColorStats other) const { return {count - other.count, length - other.length}; }
    long correction(long replacement) const { return count * replacement - length; }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    struct Edge {
        int u, v, color, length;
    };
    std::vector<Edge> edges(n - 1);
    std::vector<std::vector<int>> g(n);
    for (auto& [u, v, color, length] : edges) {
        std::cin >> u >> v >> color >> length;
        --u, --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    auto tree = Tree::from_graph(g);
    RectangleAddPointGet<ColorStats> stats;
    std::vector<long> dist(n);
    for (auto [u, v, color, length] : edges) {
        int child = tree.parent(u) == v ? u : v;
        dist[child] = length;
        // 根から z への道がこの辺を通る条件は、z が child の部分木にあること。
        // その部分木 × この色の1列に、本数と元の長さを加算する。
        auto [l, r] = tree.subtree_range(child);
        stats.add_rect(l, r, color, color + 1, {1, length});
    }
    for (int i = 1; i < n; ++i) {
        int v = tree.vertex_at(i);
        dist[v] += dist[tree.parent(v)];
    }

    struct Query {
        int a, b, lca;
        long original, replacement;
    };
    std::vector<Query> queries;
    queries.reserve(q);
    while (q--) {
        int x, y, u, v;
        std::cin >> x >> y >> u >> v;
        --u, --v;
        int w = tree.lca(u, v);
        auto at = [&](int z) { return stats.add_query(tree.tin(z), x); };
        queries.push_back({at(u), at(v), at(w), dist[u] + dist[v] - 2 * dist[w], y});
    }
    auto sums = stats.solve();
    for (auto [a, b, lca, original, y] : queries) {
        // 色 x の各辺で「新しい長さ − 元の長さ」だけ距離が変わる。
        std::cout << original + sums[a].correction(y) + sums[b].correction(y) - 2 * sums[lca].correction(y) << '\n';
    }
}
