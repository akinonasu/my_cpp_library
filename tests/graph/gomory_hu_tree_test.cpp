#include "graph/gomory_hu_tree.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using Edges = std::vector<std::tuple<int, int, long>>;

void check(int n, const Edges& edges) {
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (auto [u, v, w] : edges) {
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    auto tree = gomory_hu_tree(g);
    assert(int(tree.size()) == n);
    int arcs = 0;
    for (int u = 0; u < n; ++u) {
        for (auto [v, w] : tree[u]) {
            assert(0 <= v && v < n && v != u && w >= 0);
            assert(std::count(tree[v].begin(), tree[v].end(), std::pair(u, w)) == 1);
            ++arcs;
        }
    }
    assert(arcs == 2 * std::max(n - 1, 0));

    // 元の無向辺を 1 本ずつ数える。最小でないカットは long を超え得る。
    std::vector<__int128_t> capacity(1 << n);
    for (int mask = 0; mask < (1 << n); ++mask) {
        for (auto [u, v, w] : edges) {
            if ((mask >> u ^ mask >> v) & 1) capacity[mask] += w;
        }
    }
    for (int s = 0; s < n; ++s) {
        int seen = 0;
        auto dfs = [&](auto& self, int u, int parent, long value) -> int {
            assert(!(seen >> u & 1));
            seen |= 1 << u;
            if (u != s) {
                __int128_t best = capacity[1 << s];
                for (int mask = 0; mask < (1 << n); ++mask) {
                    if ((mask >> s & 1) && !(mask >> u & 1)) best = std::min(best, capacity[mask]);
                }
                assert(best == value);
            }
            int side = 1 << u;
            for (auto [v, w] : tree[u]) {
                if (v == parent) continue;
                int subtree = self(self, v, u, std::min(value, w));
                // 経路上の最小値だけでなく、木の各辺を切った分割そのものを確認する。
                assert(capacity[subtree] == w);
                side |= subtree;
            }
            return side;
        };
        assert(dfs(dfs, s, -1, std::numeric_limits<long>::max()) == (1 << n) - 1);
    }
}

int main() {
    check(0, {});
    check(1, {{0, 0, 12}});
    check(5, {});
    check(6, {{0, 2, 0}, {2, 1, 7}, {1, 2, 1}, {2, 2, 6}, {4, 5, 2}});
    check(3, {{0, 2, 5}, {2, 1, 1}});            // 処理済みの 1 を 2 の下に移す
    check(3, {{0, 1, 1}, {0, 2, 2}, {1, 2, 3}}); // 1 と 2 の上下が入れ替わる
    constexpr long hi = std::numeric_limits<long>::max();
    check(4, {{0, 1, hi}, {1, 2, hi - 1}, {1, 2, 1}, {1, 3, hi}, {2, 2, hi}});

    // 5 頂点の各辺を「なし・容量 1・容量 2」の 3 通りから選ぶ全 3^10 通り。
    for (int code = 0; code < 59049; ++code) {
        Edges edges;
        int x = code;
        for (int u = 0; u < 5; ++u) {
            for (int v = 0; v < u; ++v) {
                if (x % 3 != 0) edges.emplace_back(u, v, x % 3);
                x /= 3;
            }
        }
        check(5, edges);
    }
    std::mt19937 rng(20261216);
    for (int i = 0; i < 1000; ++i) {
        int n = 2 + int(rng() % 8), m = int(rng() % 50);
        Edges edges;
        for (int j = 0; j < m; ++j) edges.emplace_back(rng() % n, rng() % n, rng() % 10);
        check(n, edges);
    }
}
