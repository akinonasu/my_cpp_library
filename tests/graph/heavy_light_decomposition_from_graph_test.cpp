#include "graph/heavy_light_decomposition.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using Interval = std::pair<int, int>;

void check(const HeavyLightDecomposition& hld, const HeavyLightDecomposition& old, const std::vector<std::vector<int>>& g, int root) {
    int n = int(g.size());
    auto values = hld.reorder(g);
    for (int v = 0; v < n; ++v) {
        assert(hld.order()[hld.index(v)] == v);
        assert(values[hld.index(v)] == g[v]);
    }
    std::vector<int> parents(n, -1), depths(n), order{root};
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        for (int v : g[u]) {
            if (v == parents[u]) continue;
            parents[v] = u;
            depths[v] = depths[u] + 1;
            order.push_back(v);
        }
    }
    std::vector<int> rev(n, -1);
    for (int u = 0; u < n; ++u) {
        assert(hld.parent(u) == old.parent(u) && hld.parent(u) == parents[u]);
        assert(hld.depth(u) == old.depth(u) && hld.depth(u) == depths[u]);
        assert(hld.subtree_size(u) == old.subtree_size(u));
        assert(hld.index(u) == old.index(u) && hld.get_pos(u) == hld.index(u));
        assert(hld.subtree_range(u) == old.subtree_range(u));
        assert(hld.subtree_l(u) == old.subtree_l(u) && hld.subtree_r(u) == old.subtree_r(u));
        assert(rev.at(hld.index(u)) == -1);
        rev[hld.index(u)] = u;
        for (int k = 0, v = u; k <= depths[u]; ++k, v = parents[v]) {
            assert(hld.kth_ancestor(u, k) == old.kth_ancestor(u, k) && hld.kth_ancestor(u, k) == v);
        }
        assert(hld.kth_ancestor(u, depths[u] + 1) == -1);
        assert(hld.kth_ancestor(u, -1) == -1);
        for (int v : g[u]) {
            int child = parents[u] == v ? u : v;
            assert(hld.edge_to_child(u, v) == old.edge_to_child(u, v) && hld.edge_to_child(u, v) == child);
        }
    }

    for (int u = 0; u < n; ++u) {
        // 部分木の頂点は独立な親配列から数える。
        std::vector<int> subtree;
        for (int v = 0; v < n; ++v) {
            for (int p = v; p != -1; p = parents[p]) {
                if (p == u) {
                    subtree.push_back(v);
                    break;
                }
            }
        }
        for (bool edge : {false, true}) {
            std::vector<Interval> a, b;
            hld.subtree_query(u, edge, [&](int l, int r) { a.emplace_back(l, r); });
            old.subtree_query(u, edge, [&](int l, int r) { b.emplace_back(l, r); });
            assert(a == b);
            std::vector<int> got;
            for (auto [l, r] : a)
                for (int t = l; t < r; ++t) got.push_back(rev[t]);
            std::sort(got.begin(), got.end());
            auto want = subtree;
            if (edge) std::erase(want, u);
            assert(got == want);
        }
        for (int v = 0; v < n; ++v) {
            // u, v の親をたどってパスと LCA を求める。
            int x = u, y = v;
            std::vector<int> up, down;
            while (x != y) {
                if (depths[x] >= depths[y]) {
                    up.push_back(x);
                    x = parents[x];
                } else {
                    down.push_back(y);
                    y = parents[y];
                }
            }
            assert(hld.lca(u, v) == old.lca(u, v) && hld.lca(u, v) == x);
            assert(hld.dist(u, v) == int(up.size() + down.size()));
            for (bool edge : {false, true}) {
                auto expected = up;
                if (!edge) expected.push_back(x);
                expected.insert(expected.end(), down.rbegin(), down.rend());

                // 可換演算、非可換演算の区間列が既存構築 API と一致すること。
                std::vector<Interval> a, b;
                hld.path_query(u, v, edge, [&](int l, int r) { a.emplace_back(l, r); });
                old.path_query(u, v, edge, [&](int l, int r) { b.emplace_back(l, r); });
                assert(a == b);
                std::vector<int> got;
                for (auto [l, r] : a)
                    for (int t = l; t < r; ++t) got.push_back(rev[t]);
                std::sort(got.begin(), got.end());
                auto sorted = expected;
                std::sort(sorted.begin(), sorted.end());
                assert(got == sorted);

                using Segment = std::tuple<int, int, bool>;
                std::vector<Segment> p, q;
                hld.path_non_commutative_query(u, v, edge,
                    [&](int l, int r) { p.emplace_back(l, r, true); },
                    [&](int l, int r) { p.emplace_back(l, r, false); });
                old.path_non_commutative_query(u, v, edge,
                    [&](int l, int r) { q.emplace_back(l, r, true); },
                    [&](int l, int r) { q.emplace_back(l, r, false); });
                assert(p == q);
                got.clear();
                for (auto [l, r, reversed] : p) {
                    if (reversed) {
                        while (l < r) got.push_back(rev[--r]);
                    } else {
                        while (l < r) got.push_back(rev[l++]);
                    }
                }
                assert(got == expected);
                if (!edge) {
                    for (int k = 0; k < int(expected.size()); ++k)
                        assert(hld.jump(u, v, k) == old.jump(u, v, k) && hld.jump(u, v, k) == expected[k]);
                    assert(hld.jump(u, v, int(expected.size())) == -1);
                    assert(hld.jump(u, v, -1) == -1);
                }
            }
        }
    }
}

int main() {
    // 1 頂点の木。既定の根で、再構築も可能。
    {
        std::vector<std::vector<int>> g(1);
        auto hld = HeavyLightDecomposition::from_graph(g);
        HeavyLightDecomposition old(1);
        old.build();
        check(HeavyLightDecomposition(g), old, g, 0);
        check(hld, old, g, 0);
        hld.build();
        check(hld, old, g, 0);
    }

    // 重い子が同率でも隣接順を守る。各頂点の隣接順はそのまま保持する。
    {
        std::vector<std::vector<int>> g{{3, 2}, {3}, {0}, {1, 4, 0, 5}, {3, 6}, {3}, {4}};
        auto hld = HeavyLightDecomposition::from_graph(g, 3);
        const std::vector<int> first{3, 4, 6, 1, 0, 2, 5};
        for (int t = 0; t < 7; ++t) assert(hld.index(first[t]) == t);
        g[3] = {0, 1, 4, 5};
        auto reordered = HeavyLightDecomposition::from_graph(g, 3);
        const std::vector<int> second{3, 0, 2, 1, 4, 6, 5};
        for (int t = 0; t < 7; ++t) assert(reordered.index(second[t]) == t);
        assert(hld.index(4) == 1);  // 構築後は呼び出し元の g の変更に依存しない。
    }

    std::mt19937 rng(438);
    for (int t = 0; t < 300; ++t) {
        int n = int(rng() % 30) + 1;
        std::vector<int> labels(n);
        for (int i = 0; i < n; ++i) labels[i] = i;
        std::shuffle(labels.begin(), labels.end(), rng);
        std::vector<std::pair<int, int>> edges;
        for (int i = 1; i < n; ++i) {
            int u = labels[i], v = labels[rng() % i];
            if (rng() % 2) std::swap(u, v);
            edges.emplace_back(u, v);
        }
        std::shuffle(edges.begin(), edges.end(), rng);
        HeavyLightDecomposition old(n);
        std::vector<std::vector<int>> g(n);
        for (auto [u, v] : edges) {
            g[u].push_back(v);
            g[v].push_back(u);
            old.add_edge(u, v);
        }

        int root = int(rng() % n);
        old.build(root);
        auto hld = HeavyLightDecomposition::from_graph(g, root);
        HeavyLightDecomposition direct(g, root);
        check(direct, hld, g, root);
        check(hld, old, g, root);
        root = (root + 1) % n;
        hld.build(root);
        old.build(root);
        direct.build(root);
        check(direct, old, g, root);
        check(hld, old, g, root);
    }

    // 最大規模の一本道で根を末端に置き、逆向きの根にも再構築。
    constexpr int n = 200000;
    std::vector<std::vector<int>> g(n);
    for (int u = 0; u < n - 1; ++u) {
        g[u].push_back(u + 1);
        g[u + 1].push_back(u);
    }
    auto hld = HeavyLightDecomposition::from_graph(std::move(g), n - 1);
    assert(hld.dist(0, n - 1) == n - 1);
    for (int v = 0; v < n; ++v)
        assert(hld.subtree_range(v) == std::make_pair(n - 1 - v, n));
    hld.build(0);
    for (int v = 0; v < n; ++v)
        assert(hld.subtree_range(v) == std::make_pair(v, n));
    assert(hld.jump(n - 1, 0, n - 1) == 0);
}
