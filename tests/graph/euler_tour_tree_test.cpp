#include "graph/euler_tour_tree.hpp"

#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <utility>
#include <vector>

// p を通らず v からたどれる頂点を、隣接行列から列挙する。
using Graph = std::vector<std::vector<int>>;
std::vector<int> side(const Graph& g, int v, int p) {
    int n = int(g.size());
    std::vector<int> seen(n), q{v};
    seen[v] = seen[p] = 1;
    for (int i = 0; i < int(q.size()); ++i) {
        for (int w = 0; w < n; ++w) {
            if (g[q[i]][w] && !seen[w]) {
                seen[w] = 1;
                q.push_back(w);
            }
        }
    }
    return q;
}

int main() {
    EulerTourTree initial({{2}, {}, {3, 0}, {2}}, {1, 2, 3, 4});
    assert(!initial.same(0, 1) && initial.subtree_sum(2, 0) == 7);
    initial.subtree_add(2, 0, 2);
    assert(initial.cut(0, 2) && initial.link(1, 3));
    assert(initial.subtree_sum(3, 2) == 8 && !initial.same(0, 3));

    EulerTourTree empty({}), singleton({-4});
    assert(singleton.same(0, 0) && !singleton.link(0, 0) && !singleton.cut(0, 0));
    assert(singleton.get(0) == -4);
    constexpr long high = std::numeric_limits<long>::max(), low = std::numeric_limits<long>::min();
    EulerTourTree t({low, 0, high});
    assert(t.link(2, 1) && t.link(0, 1));
    assert(!t.link(0, 2) && !t.cut(2, 0));
    t.subtree_add(1, 0, high);
    assert(t.subtree_sum(1, 0) == 3 * __int128_t(high));
    t.subtree_add(1, 2, low);
    assert(t.subtree_sum(1, 2) == 2 * __int128_t(low) - 1);
    std::ostringstream out;
    auto* saved = std::cerr.rdbuf(out.rdbuf());
    empty.dump();
    t.dump();
    std::cerr.rdbuf(saved);
#ifdef LOCAL
    assert(out.str() == "[]\n[-18446744073709551616 -1 18446744073709551614]\n");
#else
    assert(out.str().empty());
#endif
    assert(t.cut(2, 1) && !t.cut(1, 2) && !t.same(1, 2));
    assert(t.link(2, 0) && t.subtree_sum(0, 1) == -2);

    std::mt19937 rng(338164);
    for (int n = 2; n <= 24; ++n) {
        Graph g(n, std::vector<int>(n));
        std::vector<long> a(n);
        for (auto& x : a) x = long(rng() % 201) - 100;
        EulerTourTree tree(a);
        std::vector<std::pair<int, int>> edges;
        for (int v = 1; v < n; ++v) {
            int p = int(rng() % v);
            assert(tree.link(v, p));
            g[v][p] = g[p][v] = 1;
            edges.emplace_back(v, p);
        }
        for (int step = 0; step < 3000; ++step) {
            int i = int(rng() % edges.size());
            auto [v, p] = edges[i];
            if (rng() & 1) std::swap(v, p);
            auto s = side(g, v, p);
            int type = int(rng() % 4);
            if (type == 0) {
                auto other = side(g, p, v);
                assert(tree.cut(v, p));
                g[v][p] = g[p][v] = 0;
                int u = s[rng() % s.size()], w = other[rng() % other.size()];
                assert(!tree.same(u, w) && tree.same(v, u));
                assert(tree.link(u, w));
                g[u][w] = g[w][u] = 1;
                edges[i] = {u, w};
            } else if (type == 1) {
                long delta = long(rng()) - (1L << 31);
                tree.subtree_add(v, p, delta);
                for (int u : s) a[u] += delta;
            } else {
                long sum = 0;
                for (int u : s) sum += a[u];
                assert(tree.subtree_sum(v, p) == sum);
            }
        }
        for (int v = 0; v < n; ++v) assert(tree.get(v) == a[v]);
    }

    // 深い列を持つ一本道。遅延加算を残して中央を切り、両端をつなぐ。
    constexpr int n = 200000;
    EulerTourTree path(std::vector<long>(n, 10000000));
    for (int i = 1; i < n; ++i) assert(path.link(i - 1, i));
    path.subtree_add(1, 0, 10000000);
    assert(path.cut(n / 2, n / 2 - 1) && path.link(0, n - 1));
    assert(path.subtree_sum(n - 1, 0) == 10000000L * n);
    assert(path.subtree_sum(0, n - 1) == 10000000L * (n - 1));
}
