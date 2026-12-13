#include "graph/connectivity/offline_dynamic_bipartiteness.hpp"
#include <cassert>
#include <random>
#include <vector>

bool brute(const std::vector<std::vector<int>>& edges, int start) {
    int n = int(edges.size());
    std::vector<int> color(n, -1);
    for (int s = 0; s < n; ++s) {
        if (color[s] != -1 || (start >= 0 && s != start)) continue;
        std::vector<int> q{s};
        color[s] = 0;
        for (int i = 0; i < int(q.size()); ++i) {
            int u = q[i];
            for (int v = 0; v < n; ++v) {
                if (!edges[u][v]) continue;
                if (color[v] == color[u]) return false;
                if (color[v] != -1) continue;
                color[v] = color[u] ^ 1;
                q.push_back(v);
            }
        }
    }
    return true;
}

int main() {
    OfflineDynamicBipartiteness empty(0);
    assert(empty.solve().empty());
    empty.query_all();
    assert(empty.solve() == std::vector<int>{1});

    OfflineDynamicBipartiteness g(std::vector<std::vector<int>>{{1, 1}, {0, 0}, {2, 2}});
    g.dump();
    g.query_all();
    g.query_component(1);
    g.add_edge(1, 2);
    g.query_component(0);
    assert(g.remove_edge(1, 0));
    g.query_component(0);
    assert(g.remove_edge(0, 1));
    g.query_component(0);
    assert(!g.remove_edge(0, 1));
    assert(g.remove_edge(2, 2));
    g.query_all();
    assert((g.solve() == std::vector<int>{0, 1, 0, 0, 1, 1}));

    std::mt19937 rng(23417);
    for (int trial = 0; trial < 2000; ++trial) {
        int n = 1 + rng() % 10;
        OfflineDynamicBipartiteness dc(n);
        std::vector<std::vector<int>> edges(n, std::vector<int>(n));
        std::vector<int> want;
        for (int step = 0; step < 100; ++step) {
            int u = rng() % n, v = rng() % n, op = rng() % 6;
            if (op < 2) {
                dc.add_edge(u, v);
                ++edges[u][v];
                if (u != v) ++edges[v][u];
            } else if (op < 4) {
                bool ok = dc.remove_edge(u, v);
                assert(ok == (edges[u][v] > 0));
                if (ok) {
                    --edges[u][v];
                    if (u != v) --edges[v][u];
                }
            } else {
                int i = op == 4 ? dc.query_all() : dc.query_component(u);
                assert(i == int(want.size()));
                want.push_back(brute(edges, op == 4 ? -1 : u));
            }
            if (step == 49) assert(dc.solve() == want);
        }
        assert(dc.solve() == want);
        assert(dc.solve() == want);
    }

    constexpr int n = 200000;
    OfflineDynamicBipartiteness large(n);
    for (int i = 1; i < n; ++i) large.add_edge(i - 1, i);
    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) large.add_edge(0, 2);
        else assert(large.remove_edge(0, 2));
        large.query_component(i);
    }
    auto ans = large.solve();
    for (int i = 0; i < n; ++i) assert(ans[i] == i % 2);
}
