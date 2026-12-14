#include <cassert>
#include <random>
#include "graph/small_cycles.hpp"

using Edges = std::vector<std::pair<int, int>>;

void check(int n, const Edges& edges) {
    std::vector<std::vector<int>> count(n, std::vector<int>(n)), g(n);
    for (auto [u, v] : edges) {
        if (u == v) continue;
        if (count[u][v] == 0) {
            g[u].push_back(v);
            g[v].push_back(u);
        }
        ++count[u][v];
        ++count[v][u];
    }

    // 単純化したグラフの 3 頂点の組を全探索し、重複・漏れ・順序を確認する。
    std::vector<std::array<int, 3>> expected, actual;
    for (int a = 0; a < n; ++a) {
        for (int b = a + 1; b < n; ++b) {
            for (int c = b + 1; c < n; ++c) {
                if (count[a][b] && count[b][c] && count[c][a]) expected.push_back({a, b, c});
            }
        }
    }
    auto key = [&](int v) { return std::pair{g[v].size(), v}; };
    enumerate_triangles(g, [&](int a, int b, int c) {
        assert(key(a) < key(b) && key(b) < key(c));
        std::array<int, 3> t{a, b, c};
        std::sort(t.begin(), t.end());
        actual.push_back(t);
    });
    std::sort(actual.begin(), actual.end());
    assert(actual == expected);

    // 先頭の辺を向きまで固定すれば、残る 2 頂点の順序が一意に定まる。
    auto ans = count_four_cycles_per_edge(n, edges);
    assert(ans.size() == edges.size());
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [x, y] = edges[i];
        long total = 0;
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                if (x == y || x == u || y == v) continue;
                total += long(count[y][u]) * count[u][v] * count[v][x];
            }
        }
        assert(ans[i] == total);
    }
}

int main() {
    for (int n = 0; n <= 6; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            Edges edges;
            int bit = 0;
            for (int a = 0; a < n; ++a) {
                for (int b = a + 1; b < n; ++b) {
                    if ((mask >> bit++) & 1) edges.emplace_back(a, b);
                }
            }
            check(n, edges);
        }
    }
    std::mt19937 rng(20261215);
    for (int t = 0; t < 2000; ++t) {
        int n = 1 + int(rng() % 10);
        Edges edges(rng() % 30);
        for (auto& [u, v] : edges) {
            u = int(rng() % n);
            v = int(rng() % n);
        }
        check(n, edges);
    }

    // 1 辺を固定しても残り 3 辺の選び方が 32 bit を超える。
    constexpr int k = 75000;
    Edges edges;
    for (int i = 0; i < 4; ++i) edges.insert(edges.end(), k, {i, (i + 1) % 4});
    for (long x : count_four_cycles_per_edge(4, edges)) assert(x == long(k) * k * k);
}
