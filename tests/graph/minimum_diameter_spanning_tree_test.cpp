#include "graph/minimum_diameter_spanning_tree.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using Edge = std::tuple<int, int, long>;

// n-1 本の候補で連結性を確認し、全頂点から木をたどって直径を直接計算。
__int128_t diameter(int n, const std::vector<Edge>& edges, const std::vector<int>& ids) {
    assert(int(ids.size()) == n - 1);
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int i : ids) {
        assert(0 <= i && i < int(edges.size()));
        auto [u, v, w] = edges[i];
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    __int128_t result = 0;
    for (int start = 0; start < n; ++start) {
        std::vector<__int128_t> dist(n, -1);
        dist[start] = 0;
        std::vector<int> q{start};
        for (int i = 0; i < int(q.size()); ++i) {
            int u = q[i];
            for (auto [v, w] : g[u]) {
                if (dist[v] != -1) continue;
                dist[v] = dist[u] + w;
                result = std::max(result, dist[v]);
                q.push_back(v);
            }
        }
        if (int(q.size()) != n) return -1;
    }
    return result;
}

void check(int n, const std::vector<Edge>& edges) {
    int m = int(edges.size());
    __int128_t best = -1;
    for (unsigned mask = 0; mask < (1U << m); ++mask) {
        if (std::popcount(mask) != n - 1) continue;
        std::vector<int> ids;
        for (int i = 0; i < m; ++i) {
            if (mask >> i & 1U) ids.push_back(i);
        }
        auto d = diameter(n, edges, ids);
        if (d != -1 && (best == -1 || d < best)) best = d;
    }
    auto [d, ids] = minimum_diameter_spanning_tree(n, edges);
    assert(d == best);
    if (best == -1) {
        assert(ids.empty());
    } else {
        assert(diameter(n, edges, ids) == d);
    }
}

int main() {
    auto empty = minimum_diameter_spanning_tree(0, {});
    assert(empty.diameter == 0 && empty.edge_ids.empty());
    check(1, {});
    check(1, {{0, 0, 2}});
    check(3, {{0, 0, 1}, {1, 2, 5}});
    check(2, {{0, 1, 3}, {1, 0, 1}, {0, 1, 99}});
    check(4, {{0, 1, 1}, {1, 2, 6}, {2, 3, 2}, {0, 1, 4}, {0, 3, 12}});
    constexpr long inf = std::numeric_limits<long>::max();
    check(2, {{1, 0, inf}});
    check(3, {{0, 1, inf - 1}, {1, 2, 1}, {0, 2, inf}});

    // 4 頂点の 6 組ごとに辺なし・重み 0, 1, 4 を全列挙。
    for (int mask = 0; mask < 4096; ++mask) {
        std::vector<Edge> edges;
        int code = mask;
        for (int u = 0; u < 4; ++u) {
            for (int v = 0; v < u; ++v) {
                int x = code % 4;
                code /= 4;
                if (x) edges.emplace_back(u, v, (x - 1) * (x - 1));
            }
        }
        check(4, edges);
    }

    std::mt19937 rng(12345);
    for (int rep = 0; rep < 1200; ++rep) {
        int n = 1 + int(rng() % 7);
        int m = n - 1 + int(rng() % 6);
        std::vector<Edge> edges;
        for (int i = 0; i < m; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            if (rep % 2 && i < n - 1) {
                u = i + 1;
                v = int(rng() % u);
            }
            edges.emplace_back(u, v, rng() % 9);
        }
        check(n, edges);
    }
}
