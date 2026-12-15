#include "graph/tree_path_affine_sum.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Tree = TreePathAffineSum<mint>;

// 各始点から全頂点へ実際に進み、通った辺の関数を順に適用する。
std::vector<mint> naive(const std::vector<mint>& a, const std::vector<Tree::Edge>& edges) {
    int n = int(a.size());
    std::vector<std::vector<std::pair<int, int>>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        auto e = edges[i];
        g[e.u].emplace_back(e.v, i);
        g[e.v].emplace_back(e.u, i);
    }
    std::vector<mint> sums(n);
    auto visit = [&](auto& self, int u, int p, mint x) -> void {
        sums[u] += x;
        for (auto [v, i] : g[u]) {
            if (v != p) self(self, v, u, edges[i].b * x + edges[i].c);
        }
    };
    for (int i = 0; i < n; ++i) visit(visit, i, -1, a[i]);
    return sums;
}

int main() {
    Tree singleton({2}, {});
    assert(singleton.sum(0) == 2);
    singleton.set_vertex(0, -1);
    assert(singleton.sum(0) == -1);

    TreePathAffineSum<long> line({1, 2, 4}, {{1, 0, 2, 1}, {1, 2, 3, 5}});
    assert(line.sum(0) == 41 && line.sum(1) == 22 && line.sum(2) == 29);
    line.set_edge(1, 0, 7);
    line.set_vertex(0, 10);
    assert(line.sum(2) == 18 && line.sum(0) == 30);
    line.dump();

    std::mt19937 rng(84571);
    auto slope = [&]() -> mint { return rng() % 4 == 0 ? 0 : rng(); };
    for (int trial = 0; trial < 300; ++trial) {
        int n = 1 + int(rng() % 25);
        std::vector<mint> a(n);
        for (auto& x : a) x = rng();
        std::vector<Tree::Edge> edges;
        for (int v = 1; v < n; ++v) {
            int u = int(rng() % v);
            edges.push_back({u, v, slope(), rng()});
            if (rng() & 1) std::swap(edges.back().u, edges.back().v);
        }
        std::shuffle(edges.begin(), edges.end(), rng);
        Tree tree(a, edges);
        for (int q = 0; q <= 60; ++q) {
            if (q > 0) {
                if (n == 1 || (rng() & 1)) {
                    int v = int(rng() % n);
                    a[v] = rng();
                    tree.set_vertex(v, a[v]);
                } else {
                    int i = int(rng() % (n - 1));
                    edges[i].b = slope();
                    edges[i].c = rng();
                    tree.set_edge(i, edges[i].b, edges[i].c);
                }
            }
            auto expected = naive(a, edges);
            for (int v = 0; v < n; ++v) assert(tree.sum(v) == expected[v]);
        }
    }
}
