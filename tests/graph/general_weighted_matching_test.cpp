#include "graph/general_weighted_matching.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<std::pair<int, long>>>;

// 一つの頂点を残すか、ほかの未処理頂点と組にするかを全探索する。
void check(const Graph& g) {
    int n = int(g.size());
    std::vector<std::vector<long>> w(n, std::vector<long>(n));
    for (int u = 0; u < n; ++u)
        for (auto [v, c] : g[u]) w[u][v] = w[v][u] = std::max(w[u][v], c);

    std::vector<__int128_t> dp(1 << n);
    for (int s = 1; s < (1 << n); ++s) {
        int u = std::countr_zero(unsigned(s)), rest = s & (s - 1);
        dp[s] = dp[rest];
        for (int t = rest; t; t &= t - 1) {
            int v = std::countr_zero(unsigned(t));
            dp[s] = std::max(dp[s], dp[rest ^ (1 << v)] + w[u][v]);
        }
    }
    auto [weight, pairs] = general_weighted_matching(g);
    assert(weight == dp.back());
    std::vector<char> used(n);
    int last = -1;
    __int128_t sum = 0;
    for (auto [u, v] : pairs) {
        assert(last < u && u < v && v < n);
        assert(!used[u] && !used[v] && w[u][v] > 0);
        used[u] = used[v] = true;
        sum += w[u][v];
        last = u;
    }
    assert(sum == weight);
}

int main() {
    constexpr long hi = std::numeric_limits<long>::max();
    check({});
    check({{{0, hi}}});
    check({{{1, 0}}, {{2, -1}}, {}});
    check({{{1, 4}, {1, hi}, {2, hi}}, {{2, hi}, {3, hi - 1}}, {{3, hi}}, {}});
    check({{{1, 12}, {2, 5}}, {{2, 4}, {3, 6}}, {}, {}}); // 2 本選ぶより 1 本が重い。

    // 5 頂点の各辺を「なし / 重み 1 / 重み 2」にした全グラフ。
    for (int mask = 0; mask < 59049; ++mask) {
        Graph g(5);
        int k = mask;
        for (int u = 0; u < 5; ++u) {
            for (int v = 0; v < u; ++v) {
                if (k % 3) g[u].emplace_back(v, k % 3);
                k /= 3;
            }
        }
        check(g);
    }
    std::mt19937_64 rng(52446);
    for (int rep = 0; rep < 2400; ++rep) {
        int n = 1 + int(rng() % 12), m = int(rng() % (n * n + 1));
        Graph g(n);
        for (int i = 0; i < m; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            long w = rep % 3 == 0 ? long(rng() % 7) - 2 : long(rng() % 100000);
            if (rep % 3 == 1) w = hi - w;
            g[u].emplace_back(v, w);
            if (rng() & 1) g[v].emplace_back(u, w);
        }
        check(g);
    }
}
