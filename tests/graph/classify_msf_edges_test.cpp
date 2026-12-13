#include "graph/spanning_tree/classify_msf_edges.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using Edges = std::vector<std::tuple<int, int, long>>;

// 森となる全ての辺集合を列挙し、最大辺数、最小総費用の順で比較する。
std::vector<MsfEdge> brute(int n, const Edges& edges) {
    int m = int(edges.size()), best = -1, any = 0, all = 0;
    __int128_t cost = 0;
    for (int mask = 0; mask < (1 << m); ++mask) {
        std::vector<int> color(n);
        std::iota(color.begin(), color.end(), 0);
        int count = 0;
        __int128_t total = 0;
        bool cycle = false;
        for (int i = 0; i < m; ++i) {
            if (!(mask >> i & 1)) continue;
            auto [u, v, w] = edges[i];
            if (color[u] == color[v]) {
                cycle = true;
                break;
            }
            int from = color[u], to = color[v];
            for (int& x : color) {
                if (x == from) x = to;
            }
            ++count;
            total += w;
        }
        if (cycle) continue;
        if (count > best || (count == best && total < cost)) {
            best = count;
            cost = total;
            any = all = mask;
        } else if (count == best && total == cost) {
            any |= mask;
            all &= mask;
        }
    }
    std::vector<MsfEdge> res(m);
    for (int i = 0; i < m; ++i) res[i] = (all >> i & 1) ? MsfEdge::All : (any >> i & 1) ? MsfEdge::Some
                                                                                        : MsfEdge::None;
    return res;
}

void check(int n, const Edges& edges) {
    auto expected = brute(n, edges);
    assert(classify_msf_edges(n, edges) == expected);
    std::vector<std::vector<std::pair<int, long>>> g(n);
    std::vector<std::vector<MsfEdge>> rows(n);
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [u, v, w] = edges[i];
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
        rows[std::min(u, v)].push_back(expected[i]);
    }
    std::vector<MsfEdge> adj;
    for (const auto& row : rows) adj.insert(adj.end(), row.begin(), row.end());
    assert(classify_msf_edges(g) == adj);
}

int main() {
    check(0, {});
    check(5, {});
    check(6, {{1, 0, -2}, {1, 2, -1}, {0, 2, -1}, {1, 1, -9}, {4, 3, 2}, {3, 4, 2}, {0, 1, 9}});
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    check(5, {{0, 1, lo}, {1, 2, lo}, {2, 3, lo}, {3, 0, lo}, {3, 4, hi}, {1, 4, hi}});
    std::mt19937 rng(7105);
    for (int t = 0; t < 2500; ++t) {
        int n = 1 + int(rng() % 7), m = int(rng() % 11);
        Edges edges;
        for (int i = 0; i < m; ++i) edges.emplace_back(rng() % n, rng() % n, long(rng() % 5) - 2);
        check(n, edges);
    }
    constexpr int n = 100000;
    Edges chain;
    for (int i = 1; i < n; ++i) chain.emplace_back(i - 1, i, 0);
    assert(classify_msf_edges(n, chain) == std::vector<MsfEdge>(n - 1, MsfEdge::All));
    chain.emplace_back(n - 1, 0, 0);
    assert(classify_msf_edges(n, chain) == std::vector<MsfEdge>(n, MsfEdge::Some));
}
