#include "graph/enumerate_cliques.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<int>>;

void add_edge(Graph& g, int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

void check(const Graph& g) {
    int n = int(g.size());
    std::vector<int> freq(1 << n);
    auto key = [&](int v) { return std::pair{g[v].size(), v}; };
    enumerate_cliques(g, [&](const std::vector<int>& clique) {
        int mask = 0;
        for (int i = 0; i < int(clique.size()); ++i) {
            int v = clique[i];
            assert(0 <= v && v < n);
            if (i > 0) assert(key(clique[i - 1]) < key(v));
            mask |= 1 << v;
        }
        ++freq[mask];
    });

    // 全部分集合を調べ、非空で全ての頂点対が隣接する場合だけ 1 回出たことを確認する。
    std::vector<int> adj(n);
    for (int v = 0; v < n; ++v) {
        for (int u : g[v]) adj[v] |= 1 << u;
    }
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = mask != 0;
        for (int v = 0; v < n; ++v) {
            if ((mask >> v) & 1) ok &= (adj[v] & mask) == (mask ^ (1 << v));
        }
        assert(freq[mask] == int(ok));
    }
}

int main() {
    for (int n = 0; n <= 6; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            Graph g(n);
            int bit = 0;
            for (int v = 0; v < n; ++v) {
                for (int u = 0; u < v; ++u) {
                    if ((mask >> bit++) & 1) add_edge(g, u, v);
                }
            }
            check(g);
        }
    }

    std::mt19937 rng(20261215);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + int(rng() % 12);
        Graph g(n);
        for (int v = 0; v < n; ++v) {
            for (int u = 0; u < v; ++u) {
                if (int(rng() % 100) < t % 100) add_edge(g, u, v);
            }
        }
        for (auto& row : g) std::shuffle(row.begin(), row.end(), rng);
        check(g);
    }

    // 100 頂点 100 辺。K14、うち 9 頂点と隣接する 1 頂点、孤立点 85 個。
    Graph g(100);
    for (int v = 0; v < 14; ++v) {
        for (int u = 0; u < v; ++u) add_edge(g, u, v);
    }
    for (int v = 0; v < 9; ++v) add_edge(g, v, 14);
    int count = 0;
    enumerate_cliques(g, [&](const std::vector<int>&) { ++count; });
    assert(count == (1 << 14) - 1 + (1 << 9) + 85);
}
