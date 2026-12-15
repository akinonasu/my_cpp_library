#include "graph/root_path_affine_sum.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using TreeSum = RootPathAffineSum<mint>;
using Edge = TreeSum::Edge;

// BFS で親と辺番号を求め、各始点から根まで実際に 1 辺ずつ関数を適用する。
mint naive(const std::vector<mint>& values, const std::vector<Edge>& edges, int root) {
    int n = int(values.size());
    std::vector<std::vector<std::pair<int, int>>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        auto e = edges[i];
        g[e.u].emplace_back(e.v, i);
        g[e.v].emplace_back(e.u, i);
    }
    std::vector<int> order{root}, parent(n, -1), upward(n);
    for (int i = 0; i < int(order.size()); ++i) {
        int u = order[i];
        for (auto [v, j] : g[u]) {
            if (v == parent[u]) continue;
            order.push_back(v);
            parent[v] = u;
            upward[v] = j;
        }
    }
    mint ans = 0;
    for (int v = 0; v < n; ++v) {
        mint x = values[v];
        for (int u = v; u != root; u = parent[u]) {
            auto e = edges[upward[u]];
            x = e.b * x + e.c;
        }
        ans += x;
    }
    return ans;
}

int main() {
    TreeSum singleton({0}, {});
    assert(singleton.sum() == 0);
    singleton.set_vertex(0, -1);
    assert(singleton.sum() == -1);

    // 頂点 2 からは 2*(3*4+5)+1 = 35。逆順では 3*(2*4+1)+5 = 32。
    TreeSum tree({1, 2, 4}, {{1, 0, 2, 1}, {1, 2, 3, 5}});
    assert(tree.sum() == 1 + 5 + 35);
    tree.set_edge(0, 4, 0);
    tree.set_vertex(2, 0);
    assert(tree.sum() == 1 + 8 + 20);
    tree.dump();

    std::mt19937 rng(98859);
    for (int trial = 0; trial < 400; ++trial) {
        int n = 1 + int(rng() % 25), root = int(rng() % n);
        std::vector<mint> values(n);
        for (auto& x : values) x = rng();
        std::vector<Edge> edges;
        for (int i = 1; i < n; ++i) {
            int u = i, v = int(rng() % i);
            if (rng() & 1) std::swap(u, v);
            edges.push_back({u, v, 1 + rng() % (mint::mod() - 1), rng()});
        }
        std::shuffle(edges.begin(), edges.end(), rng);
        TreeSum ds(values, edges, root);
        assert(ds.sum() == naive(values, edges, root));
        for (int q = 0; q < 100; ++q) {
            if (n == 1 || (rng() & 1)) {
                int v = int(rng() % n);
                values[v] = rng();
                ds.set_vertex(v, values[v]);
            } else {
                int i = int(rng() % (n - 1));
                edges[i].b = 1 + rng() % (mint::mod() - 1);
                edges[i].c = rng();
                ds.set_edge(i, edges[i].b, edges[i].c);
            }
            assert(ds.sum() == naive(values, edges, root));
        }
    }
}
