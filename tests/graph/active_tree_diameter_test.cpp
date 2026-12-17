#include "graph/active_tree_diameter.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<std::pair<int, long>>>;

void add_edge(Graph& g, int x, int y, long w) {
    g[x].emplace_back(y, w);
    g[y].emplace_back(x, w);
}

// 各頂点から全頂点までの距離を直接求め、全ての部分集合で直径と端点を検査する。
void check(const Graph& g) {
    int n = int(g.size());
    std::vector<std::vector<long>> dist(n, std::vector<long>(n, -1));
    for (int s = 0; s < n; ++s) {
        std::vector<int> q{s};
        dist[s][s] = 0;
        for (int i = 0; i < int(q.size()); ++i) {
            int u = q[i];
            for (auto [v, w] : g[u]) {
                if (dist[s][v] != -1) continue;
                dist[s][v] = dist[s][u] + w;
                q.push_back(v);
            }
        }
    }

    ActiveTreeDiameter t(g);
    for (unsigned i = 0; i < (1U << n); ++i) {
        unsigned mask = i ^ (i >> 1);
        if (i) t.toggle(std::countr_zero(i));
        auto selected = [&](int v) { return bool((mask >> v) & 1); };
        long best = -1;
        for (int u = 0; u < n; ++u) {
            assert(t.get(u) == selected(u));
            if (!selected(u)) continue;
            for (int v = u; v < n; ++v) {
                if (selected(v)) best = std::max(best, dist[u][v]);
            }
        }
        auto [d, x, y] = t.diameter();
        assert(d == best);
        if (!mask) {
            assert(x == -1 && y == -1);
        } else {
            assert(0 <= x && x < n && 0 <= y && y < n);
            assert(selected(x) && selected(y) && dist[x][y] == best);
            assert((x == y) == (std::popcount(mask) == 1));
        }
    }
}

int main() {
    ActiveTreeDiameter t(std::vector<std::vector<int>>{{1}, {0, 2}, {1}}, true);
    t.set(1, false);
    t.set(1, false);
    assert(t.diameter().length == 2);
    std::ostringstream out;
    auto* saved = std::cerr.rdbuf(out.rdbuf());
    t.dump();
    std::cerr.rdbuf(saved);
#ifdef LOCAL
    assert(out.str() == "[1 0 1]\n");
#else
    assert(out.str().empty());
#endif
    t.toggle(0);
    assert(t.diameter().length == 0 && t.diameter().u == 2);
    t.set(1, true);
    assert(t.diameter().length == 1);

    Graph large(4);
    add_edge(large, 0, 1, std::numeric_limits<long>::max() - 1);
    add_edge(large, 1, 2, 1);
    add_edge(large, 1, 3, 1);
    check(large);

    std::mt19937 rng(460);
    for (int n = 1; n <= 9; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            Graph g(n);
            for (int i = 1; i < n; ++i) add_edge(g, i, int(rng() % i), trial == 0 ? 0 : long(rng() % 5));
            check(g);
        }
    }
}
