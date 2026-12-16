#include "graph/different_color_dijkstra.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <set>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<std::pair<int, long>>>;

// 色ごとに、その色の全始点から Bellman-Ford 法で距離を求める。
std::vector<long> reference(const Graph& g, const std::vector<int>& starts, const std::vector<int>& color) {
    int n = int(g.size());
    constexpr __int128_t inf = __int128_t(std::numeric_limits<long>::max()) + 1;
    std::vector<__int128_t> best(n, inf);
    std::set<int> colors;
    for (int s : starts) colors.insert(color[s]);
    for (int c : colors) {
        std::vector<__int128_t> d(n, inf);
        for (int s : starts) {
            if (color[s] == c) d[s] = 0;
        }
        for (int i = 1; i < n; ++i) {
            for (int v = 0; v < n; ++v) {
                for (auto [to, cost] : g[v]) d[to] = std::min(d[to], d[v] + cost);
            }
        }
        for (int v = 0; v < n; ++v) {
            if (color[v] != c) best[v] = std::min(best[v], d[v]);
        }
    }
    std::vector<long> ans(n, -1);
    for (int v = 0; v < n; ++v) {
        if (best[v] != inf) ans[v] = long(best[v]);
    }
    return ans;
}

int main() {
    assert(different_color_dijkstra({}, {}, {}).empty());
    assert(different_color_dijkstra(Graph(1), {}, {0}) == std::vector<long>{-1});
    assert(different_color_dijkstra(Graph(1), {0, 0}, {-1}) == std::vector<long>{-1});

    // 合流点の答えは 1 色目で決まるが、先の頂点には 2 色目も必要。近い 2 人は同色。
    Graph merge = {{{3, 1}}, {{3, 2}}, {{3, 4}}, {{4, 1}, {5, 2}}, {}, {}, {}};
    auto d = different_color_dijkstra(merge, {0, 0, 1, 2}, {1, 1, 2, 3, 1, 2, 3});
    assert((d == std::vector<long>{-1, -1, -1, 1, 5, 3, -1}));

    // 同距離の 3 色と重み 0 の閉路。どの色の頂点から見ても異色の始点がある。
    Graph zero = {{{3, 0}}, {{3, 0}}, {{3, 0}}, {{0, 0}, {1, 0}, {2, 0}}};
    assert(different_color_dijkstra(zero, {2, 1, 0}, {-1, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), -1}) == std::vector<long>(4, 0));

    // 上限ちょうどの距離と、その先の重み 0 の辺は有効。
    constexpr long hi = std::numeric_limits<long>::max();
    Graph big = {{{1, hi}}, {{2, 0}, {3, 1}}, {}, {}};
    assert((different_color_dijkstra(big, {0}, {0, 1, 1, 1}) == std::vector<long>{-1, hi, hi, -1}));

    std::mt19937 rng(245);
    for (int trial = 0; trial < 5000; ++trial) {
        int n = 1 + rng() % 12, m = rng() % (4 * n + 1), k = 1 + rng() % n;
        Graph g(n);
        std::vector<int> color(n), starts(rng() % (2 * n + 1));
        for (int& c : color) c = int(rng() % k) - 1;
        for (int& s : starts) s = rng() % n;
        while (m--) {
            int u = rng() % n, v = rng() % n;
            long cost = rng() % 5;
            if (rng() % 8 == 0) cost = hi - cost;
            g[u].emplace_back(v, cost);
        }
        assert(different_color_dijkstra(g, starts, color) == reference(g, starts, color));
    }
}
