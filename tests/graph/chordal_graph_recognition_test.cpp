#include "graph/chordal_graph_recognition.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

void add_edge(Graph& g, int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

// 小さいグラフの全頂点部分集合から、連結かつ全頂点の次数が 2 のものを探す。
bool has_hole(const Graph& g) {
    int n = int(g.size());
    std::vector<unsigned> adj(n);
    for (int v = 0; v < n; ++v) {
        for (int u : g[v]) adj[v] |= 1u << u;
    }
    for (unsigned s = 1; s < (1u << n); ++s) {
        if (std::popcount(s) < 4) continue;
        unsigned seen = 0, todo = s & -s;
        while (todo) {
            int v = std::countr_zero(todo);
            if (std::popcount(adj[v] & s) != 2) break;
            seen |= 1u << v;
            todo = (todo | adj[v]) & s & ~seen;
        }
        if (seen == s) return true;
    }
    return false;
}

void check(const Graph& g, bool expected) {
    int n = int(g.size());
    auto [ok, a] = chordal_graph_recognition(g);
    assert(ok == expected);
    int k = int(a.size());
    std::vector<int> pos(n, -1);
    for (int i = 0; i < k; ++i) {
        assert(0 <= a[i] && a[i] < n && pos[a[i]] == -1);
        pos[a[i]] = i;
    }
    if (ok) {
        assert(k == n);
        for (int v : a) {
            for (int x : g[v]) {
                if (pos[x] < pos[v]) continue;
                for (int y : g[v]) {
                    if (pos[y] > pos[x]) assert(std::find(g[x].begin(), g[x].end(), y) != g[x].end());
                }
            }
        }
    } else {
        assert(k >= 4);
        for (int i = 0; i < k; ++i) {
            int degree = 0;
            for (int u : g[a[i]]) {
                if (pos[u] == -1) continue;
                assert(pos[u] == (i + 1) % k || pos[u] == (i + k - 1) % k);
                ++degree;
            }
            assert(degree == 2);
        }
    }
}

int main() {
    for (int n = 0; n <= 6; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            Graph g(n);
            int bit = 0;
            for (int u = 0; u < n; ++u) {
                for (int v = u + 1; v < n; ++v) {
                    if ((mask >> bit++) & 1) add_edge(g, u, v);
                }
            }
            check(g, !has_hole(g));
        }
    }
    std::mt19937 rng(20261215);
    for (int rep = 0; rep < 1000; ++rep) {
        int n = 7 + int(rng() % 6);
        Graph g(n);
        unsigned p = rng() % 100;
        for (int u = 0; u < n; ++u) {
            for (int v = u + 1; v < n; ++v) {
                if (rng() % 100 < p) add_edge(g, u, v);
            }
        }
        for (auto& adj : g) std::shuffle(adj.begin(), adj.end(), rng);
        check(g, !has_hole(g));
    }
    constexpr int n = 200000;
    Graph g(n);
    for (int i = 1; i < n; ++i) add_edge(g, i - 1, i);
    check(g, true);
    add_edge(g, 0, n - 1);
    check(g, false);
}
