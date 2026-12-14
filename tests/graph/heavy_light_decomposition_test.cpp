#include "graph/heavy_light_decomposition.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

int main() {
    // 最大サイズが同じなら先に追加した子を優先し、残りは隣接順に並べる。
    HeavyLightDecomposition ties(7);
    for (int v : {1, 4, 0, 5}) ties.add_edge(3, v);
    ties.add_edge(4, 6);
    ties.add_edge(0, 2);
    ties.build(3);
    const std::vector<int> order{3, 4, 6, 1, 0, 2, 5};
    for (int i = 0; i < 7; ++i) assert(ties.index(order[i]) == i);

    std::mt19937 rng(294);
    for (int trial = 0; trial < 300; ++trial) {
        int n = 1 + int(rng() % 35), root = int(rng() % n);
        HeavyLightDecomposition hld(n);
        std::vector<int> par(n, -1), depth(n), rev(n);
        for (int i = 1; i < n; ++i) {
            int u = (root + i) % n, p = (root + int(rng() % i)) % n;
            hld.add_edge(u, p);
            par[u] = p;
            depth[u] = depth[p] + 1;
        }
        hld.build((root + 1) % n);
        hld.build(root);
        for (int u = 0; u < n; ++u) {
            assert(hld.parent(u) == par[u] && hld.depth(u) == depth[u]);
            rev.at(hld.index(u)) = u;
        }

        for (int u = 0; u < n; ++u) {
            auto [l, r] = hld.subtree_range(u);
            assert(l == hld.index(u) && r - l == hld.subtree_size(u) && r <= n);
            for (int v = 0; v < n; ++v) {
                // 親をたどって u から v への経路を復元する。
                int x = u, y = v;
                std::vector<int> up, down;
                while (x != y) {
                    if (depth[x] >= depth[y]) {
                        up.push_back(x);
                        x = par[x];
                    } else {
                        down.push_back(y);
                        y = par[y];
                    }
                }
                assert(hld.lca(u, v) == x);
                assert((l <= hld.index(v) && hld.index(v) < r) == (x == u));
                for (bool edge : {false, true}) {
                    auto expected = up;
                    if (!edge) expected.push_back(x);
                    expected.insert(expected.end(), down.rbegin(), down.rend());
                    std::vector<int> path;
                    hld.path_non_commutative_query(u, v, edge, [&](int a, int b) {
                        while (a < b) path.push_back(rev[--b]); }, [&](int a, int b) {
                        while (a < b) path.push_back(rev[a++]); });
                    assert(path == expected);
                    if (!edge) {
                        assert(hld.dist(u, v) == int(path.size()) - 1);
                        for (int k = 0; k < int(path.size()); ++k) assert(hld.jump(u, v, k) == path[k]);
                    }
                }
            }
        }
    }

    // 再帰の深さが問題になる一本道。
    constexpr int n = 200000;
    HeavyLightDecomposition chain(n);
    for (int i = 1; i < n; ++i) chain.add_edge(i - 1, i);
    chain.build();
    for (int i = 0; i < n; ++i) {
        assert(chain.subtree_range(i) == std::make_pair(i, n));
        assert(chain.kth_ancestor(n - 1, i) == n - 1 - i);
    }
    assert(chain.kth_ancestor(n - 1, n) == -1);
}
