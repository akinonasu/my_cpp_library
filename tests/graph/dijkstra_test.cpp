#include "graph/dijkstra.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <utility>
#include <vector>

template <class T>
using Graph = std::vector<std::vector<std::pair<int, T>>>;

int main() {
    assert(dijkstra(Graph<int>{}, {}).empty());
    Graph<long> g(6);
    const long hi = std::numeric_limits<long>::max();
    g[0] = {{1, hi - 2}, {2, hi}, {3, 0}};
    g[1] = {{2, 1}, {4, 2}, {5, hi}};
    g[3] = {{3, 0}};
    assert(dijkstra(g, {0, 0}) == std::vector<long>({0, hi - 2, hi - 1, 0, -1, -1}));
    assert(dijkstra(g, std::vector<int>{}) == std::vector<long>(6, -1));
    assert(dijkstra(g, 0, 1L) == std::vector<long>({0, -1, -1, 0, -1, -1}));

    Graph<long double> real{{{1, 1.5L}, {2, 3.25L}}, {{2, 0.25L}}, {}};
    assert(dijkstra(real, 0) == std::vector<long double>({0, 1.5L, 1.75L}));
    assert(dijkstra(real, 0, 1.75L) == std::vector<long double>({0, 1.5L, -1}));
    Graph<unsigned> uns{{{1, 3}}, {}, {}};
    assert(dijkstra(uns, 0) == std::vector<unsigned>({0, 3, unsigned(-1)}));
    __int128_t large = __int128_t(1) << 100;
    Graph<__int128_t> wide{{{1, large}}, {{2, large}}, {}};
    assert(dijkstra(wide, 0) == std::vector<__int128_t>({0, large, 2 * large}));

    // 多数の平行辺で同じ候補が縮み続けても、最後の距離だけを使う。
    Graph<int> parallel(33);
    for (int w = 1000; w >= 1; --w) {
        for (int v = 1; v < 33; ++v) parallel[0].emplace_back(v, w);
    }
    auto best = dijkstra(parallel, 0);
    assert(best[0] == 0 && std::all_of(best.begin() + 1, best.end(), [](int x) { return x == 1; }));

    // ランダムな有向多重グラフ・複数始点を独立の Bellman-Ford と照合する。
    std::mt19937 rng(786);
    for (int t = 0; t < 3000; ++t) {
        int n = 1 + rng() % 30, m = rng() % (4 * n + 1);
        Graph<int> graph(n);
        while (m--) {
            int a = rng() % n, b = rng() % n, w = rng() % 24;
            graph[a].emplace_back(b, w);
        }
        int inf = 1 + rng() % 80;
        std::vector<int> starts(rng() % (n + 1)), expected(n, inf);
        for (int& v : starts) {
            v = rng() % n;
            expected[v] = 0;
        }
        for (int pass = 1; pass < n; ++pass) {
            for (int v = 0; v < n; ++v) {
                for (auto [u, w] : graph[v]) expected[u] = std::min(expected[u], expected[v] + w);
            }
        }
        std::replace(expected.begin(), expected.end(), inf, -1);
        assert(dijkstra(graph, starts, inf) == expected);
    }
}
