#include "graph/spanning_tree/minimum_steiner_tree.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>

using Edges = std::vector<std::tuple<int, int, long>>;

// 全辺部分集合の連結成分を直接求め、端子をつなぐ最小費用を調べる。
long brute(int n, const Edges& edges, const std::vector<int>& terminals) {
    if (terminals.empty()) return 0;
    int m = int(edges.size());
    __int128_t best = -1;
    std::vector<int> color(n);
    for (int mask = 0; mask < (1 << m); ++mask) {
        std::iota(color.begin(), color.end(), 0);
        __int128_t total = 0;
        for (int i = 0; i < m; ++i) {
            if (!(mask >> i & 1)) continue;
            auto [u, v, w] = edges[i];
            total += w;
            int from = color[u], to = color[v];
            for (int& c : color) {
                if (c == from) c = to;
            }
        }
        bool ok = true;
        for (int v : terminals) {
            if (color[v] != color[terminals[0]]) ok = false;
        }
        if (ok && (best == -1 || total < best)) best = total;
    }
    return long(best);
}

void check(int n, const Edges& edges, const std::vector<int>& terminals, long expected) {
    auto [cost, ids] = minimum_steiner_tree(n, edges, terminals);
    assert(cost == expected);
    if (cost == -1 || terminals.empty() || std::all_of(terminals.begin(), terminals.end(), [&](int v) { return v == terminals[0]; })) {
        assert(ids.empty());
        return;
    }

    // 復元した元辺だけで端子をすべて含む木になり、辺重みの和が最適値と一致するか。
    std::vector<std::vector<int>> g(n);
    __int128_t total = 0;
    for (int id : ids) {
        assert(0 <= id && id < int(edges.size()));
        auto [u, v, w] = edges[id];
        g[u].push_back(v);
        g[v].push_back(u);
        total += w;
    }
    assert(total == cost);
    std::vector<int> queue{terminals[0]};
    std::vector<bool> seen(n);
    seen[terminals[0]] = true;
    for (int i = 0; i < int(queue.size()); ++i) {
        for (int v : g[queue[i]]) {
            if (seen[v]) continue;
            seen[v] = true;
            queue.push_back(v);
        }
    }
    for (int v : terminals) assert(seen[v]);
    assert(ids.size() + 1 == queue.size());
}

int main() {
    check(0, {}, {}, 0);
    check(1, {}, {0}, 0);
    check(3, {{0, 1, 0}}, {1, 1, 1}, 0);
    check(4, {{1, 0, 0}, {2, 3, 0}}, {2, 0, 1}, -1);
    check(4, {{0, 1, 0}, {1, 2, 0}, {2, 0, 0}, {2, 3, 0}}, {0, 1, 2, 3}, 0);
    check(4, {{0, 1, 2}, {1, 2, 2}, {2, 0, 2}, {3, 0, 1}, {1, 3, 1}, {2, 3, 1}}, {2, 0, 1}, 3);
    check(5, {{0, 0, 0}, {0, 1, 5}, {1, 0, 0}, {1, 2, 0}, {2, 0, 0}, {3, 1, 2}}, {3, 0, 2, 0}, 2);
    constexpr long mx = std::numeric_limits<long>::max();
    check(2, {{1, 0, mx}}, {0, 1}, mx);
    check(4, {{0, 3, mx - 2}, {1, 3, 1}, {2, 3, 1}, {1, 0, mx}, {2, 0, mx}}, {0, 1, 2}, mx);

    std::mt19937 rng(9571);
    for (int trial = 0; trial < 2000; ++trial) {
        int n = 1 + rng() % 7, m = rng() % 11;
        Edges edges;
        for (int i = 0; i < m; ++i) edges.emplace_back(rng() % n, rng() % n, rng() % 5);
        std::vector<int> terminals(rng() % (n + 2));
        for (int& v : terminals) v = rng() % n;
        check(n, edges, terminals, brute(n, edges, terminals));
    }

    // N = 100, M = 1000, K = 12。両端をつなぐため各区間の辺がちょうど 1 本ずつ必要。
    Edges path;
    for (int i = 0; i < 1000; ++i) path.emplace_back(i % 99, i % 99 + 1, 1'000'000'000);
    check(100, path, {0, 9, 18, 27, 36, 45, 54, 63, 72, 81, 90, 99}, 99'000'000'000L);
}
