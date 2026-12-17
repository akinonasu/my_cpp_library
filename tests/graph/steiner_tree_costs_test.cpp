#include "graph/steiner_tree_costs.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<std::pair<int, long>>>;
using Edges = std::vector<std::tuple<int, int, long>>;

Graph graph(int n, const Edges& edges) {
    Graph g(n);
    for (auto [u, v, w] : edges) {
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    return g;
}

// 辺部分集合を全探索し、指定頂点がすべて属する連結成分の各頂点を候補にする。
void check(int n, const Edges& edges, const std::vector<int>& terminals) {
    int m = int(edges.size());
    std::vector<__int128_t> best(n, -1);
    std::vector<int> color(n);
    for (int mask = 0; mask < (1 << m); ++mask) {
        std::iota(color.begin(), color.end(), 0);
        __int128_t sum = 0;
        for (int i = 0; i < m; ++i) {
            if (!(mask >> i & 1)) continue;
            auto [u, v, w] = edges[i];
            sum += w;
            int a = color[u], b = color[v];
            for (int& c : color) {
                if (c == a) c = b;
            }
        }
        for (int v = 0; v < n; ++v) {
            if (!std::all_of(terminals.begin(), terminals.end(), [&](int t) { return color[t] == color[v]; })) continue;
            if (best[v] == -1 || sum < best[v]) best[v] = sum;
        }
    }
    auto costs = steiner_tree_costs(graph(n, edges), terminals);
    assert(int(costs.size()) == n);
    for (int v = 0; v < n; ++v) assert(costs[v] == best[v]);
}

int main() {
    check(0, {}, {});
    check(1, {}, {0, 0});
    check(4, {{0, 1, 3}, {1, 2, 0}}, {});
    check(4, {{0, 1, 0}, {2, 3, 0}}, {0, 3});
    check(6, {{0, 2, 7}, {1, 2, 1}, {0, 2, 1}, {2, 2, 0}, {2, 3, 1}, {3, 4, 0}}, {0, 1, 3, 0});
    constexpr long hi = std::numeric_limits<long>::max();
    check(3, {{0, 1, hi}, {1, 2, 0}}, {1});
    check(4, {{0, 1, hi}, {1, 2, hi}, {0, 3, hi - 2}, {1, 3, 1}, {2, 3, 1}}, {0, 1, 2});

    // 4 頂点の各辺について「なし・重み 0・重み 1」の全 3^6 通りと、全指定頂点集合。
    for (int code = 0; code < 729; ++code) {
        Edges edges;
        int x = code;
        for (int u = 0; u < 4; ++u) {
            for (int v = 0; v < u; ++v) {
                if (x % 3 != 0) edges.emplace_back(u, v, x % 3 - 1);
                x /= 3;
            }
        }
        for (int mask = 0; mask < 16; ++mask) {
            std::vector<int> terminals;
            for (int v = 0; v < 4; ++v) {
                if (mask >> v & 1) terminals.push_back(v);
            }
            check(4, edges, terminals);
        }
    }

    std::mt19937 rng(28911);
    for (int i = 0; i < 2000; ++i) {
        int n = 1 + rng() % 10, m = rng() % 11;
        Edges edges;
        for (int j = 0; j < m; ++j) edges.emplace_back(rng() % n, rng() % n, rng() % 20);
        std::vector<int> terminals(rng() % 7);
        for (int& v : terminals) v = rng() % n;
        check(n, edges, terminals);
    }

    // 疎な多重パスと、遠回りの辺をすべて足した密グラフ。どちらも最適解はパス上の区間。
    std::vector<int> fixed{0, 1, 2, 3, 4, 5, 6, 7, 8};
    Edges path;
    for (int i = 0; i < 8000; ++i) path.emplace_back(i % 3999, i % 3999 + 1, 1'000'000'000);
    auto costs = steiner_tree_costs(graph(4000, path), fixed);
    for (int v = 0; v < 4000; ++v) assert(costs[v] == std::max(v, 8) * 1'000'000'000L);

    Edges dense;
    for (int u = 0; u < 80; ++u) {
        for (int v = u + 1; v < 80; ++v) dense.emplace_back(u, v, 100 * (v - u) + (v == u + 1 ? 0 : 80 - u));
    }
    costs = steiner_tree_costs(graph(80, dense), fixed);
    for (int v = 0; v < 80; ++v) assert(costs[v] == std::max(v, 8) * 100);
}
