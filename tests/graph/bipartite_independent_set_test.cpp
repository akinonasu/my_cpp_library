#include "graph/bipartite_independent_set.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 左の部分集合を決めたら、そのどの頂点とも隣接しない右頂点を全部選ぶ。
int brute(const Graph& g, int r) {
    int best = 0;
    for (unsigned mask = 0; mask < (1U << g.size()); ++mask) {
        unsigned blocked = 0;
        for (int u = 0; u < int(g.size()); ++u) {
            if ((mask >> u) & 1U) {
                for (int v : g[u]) blocked |= 1U << v;
            }
        }
        best = std::max(best, std::popcount(mask) + r - std::popcount(blocked));
    }
    return best;
}

std::vector<char> mark(int n, const std::vector<int>& vertices) {
    std::vector<char> in(n);
    int prev = -1;
    for (int v : vertices) {
        assert(prev < v && v < n);
        in[v] = true;
        prev = v;
    }
    return in;
}

void check(const Graph& g, int r, int optimum) {
    int l = int(g.size());
    auto [a, b] = bipartite_independent_set(g, r);
    auto [c, d] = bipartite_vertex_cover(g, r);
    assert(int(a.size() + b.size()) == optimum);
    assert(int(c.size() + d.size()) == l + r - optimum);
    auto left = mark(l, a), right = mark(r, b);
    auto cover_left = mark(l, c), cover_right = mark(r, d);
    for (int u = 0; u < l; ++u) {
        assert(left[u] != cover_left[u]);
        for (int v : g[u]) {
            assert(!left[u] || !right[v]);
            assert(cover_left[u] || cover_right[v]);
        }
    }
    for (int v = 0; v < r; ++v) assert(right[v] != cover_right[v]);
}

int main() {
    check({}, 0, 0);
    check({}, 3, 3);
    check(Graph(3), 0, 3);
    check({{0, 0, 0}}, 1, 1);

    for (int mask = 0; mask < (1 << 16); ++mask) {
        Graph g(4);
        for (int i = 0; i < 16; ++i) {
            if ((mask >> i) & 1) g[i / 4].push_back(i % 4);
        }
        check(g, 4, brute(g, 4));
    }

    std::mt19937 rng(445);
    for (int trial = 0; trial < 2000; ++trial) {
        int l = 1 + int(rng() % 10), r = 1 + int(rng() % 10);
        Graph g(l);
        int m = int(rng() % (2 * l * r + 1));
        while (m--) g[rng() % l].push_back(int(rng() % r));
        check(g, r, brute(g, r));
    }

    // 未マッチの左頂点から長い交互路をたどる。右を飽和するマッチングがあり、左全体が最適。
    int n = 200000;
    Graph g(n + 1);
    for (int i = 0; i < n; ++i) {
        g[i].push_back(i);
        g[i + 1].push_back(i);
    }
    check(g, n, n + 1);
}
