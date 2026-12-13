#include "graph/traversal/eulerian_trail.hpp"
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Edges = std::vector<std::pair<int, int>>;

// 各辺を使う順番と向きを全探索する。
bool brute(const Edges& edges, bool directed, int start, int mask = 0) {
    if (mask == (1 << int(edges.size())) - 1) return true;
    for (int i = 0; i < int(edges.size()); ++i) {
        if ((mask >> i) & 1) continue;
        auto [u, v] = edges[i];
        int next = mask | (1 << i);
        if (start == u && brute(edges, directed, v, next)) return true;
        if (!directed && start == v && u != v && brute(edges, directed, u, next)) return true;
    }
    return false;
}

void verify(const EulerianTrail& p, const Edges& edges, bool directed, int start, bool expected) {
    assert(p.ok == expected);
    if (!p.ok) {
        assert(p.vertices.empty() && p.edges.empty());
        return;
    }
    assert(p.edges.size() == edges.size() && p.vertices.size() == edges.size() + 1);
    if (start != -1) assert(p.vertices.front() == start);
    std::vector<char> used(edges.size());
    for (int i = 0; i < int(edges.size()); ++i) {
        int id = p.edges[i];
        assert(0 <= id && id < int(edges.size()) && !used[id]);
        used[id] = true;
        auto [u, v] = edges[id];
        int a = p.vertices[i], b = p.vertices[i + 1];
        assert((u == a && v == b) || (!directed && u == b && v == a));
    }
}

void check(int n, const Edges& edges, bool directed) {
    bool any = false;
    for (int s = 0; s < n; ++s) {
        bool exists = brute(edges, directed, s);
        any |= exists;
        verify(eulerian_trail(n, edges, directed, s), edges, directed, s, exists);
    }
    verify(eulerian_trail(n, edges, directed), edges, directed, -1, any);
}

int main() {
    auto empty = eulerian_trail(0, {});
    assert(empty.ok && empty.vertices.empty() && empty.edges.empty());
    std::vector<std::vector<int>> g{{0, 1, 0, 1}, {0, 0}};
    verify(eulerian_trail(g), {{0, 0}, {0, 1}, {0, 1}}, false, -1, true);
    verify(eulerian_trail(g, true, 1), {{0, 0}, {0, 1}, {0, 0}, {0, 1}, {1, 0}, {1, 0}}, true, 1, true);

    // 3 頂点、5 辺以下の有向・無向多重グラフを列挙する。
    for (bool directed : {false, true}) {
        Edges edges;
        auto dfs = [&](auto& self, int first) -> void {
            check(3, edges, directed);
            if (edges.size() == 5) return;
            for (int i = first; i < 9; ++i) {
                if (!directed && i / 3 > i % 3) continue;
                edges.emplace_back(i / 3, i % 3);
                self(self, i);
                edges.pop_back();
            }
        };
        dfs(dfs, 0);
    }
    std::mt19937 rng(20261213);
    for (int i = 0; i < 1000; ++i) {
        int n = 2 + int(rng() % 5), m = int(rng() % 8);
        Edges edges;
        for (int j = 0; j < m; ++j) edges.emplace_back(rng() % n, rng() % n);
        check(n, edges, i % 2);
    }

    constexpr int n = 200000;
    Edges edges;
    for (int i = 1; i < n; ++i) edges.emplace_back(i - 1, i);
    verify(eulerian_trail(n, edges, true), edges, true, 0, true);
    verify(eulerian_trail(n, edges, false, n - 1), edges, false, n - 1, true);
}
