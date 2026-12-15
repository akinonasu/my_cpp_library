#include "graph/dynamic_star_min_cut.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<std::pair<int, long>>>;

void add(Graph& g, int u, int v, long w) {
    g[u].emplace_back(v, w);
    g[v].emplace_back(u, w);
}

// 中心を含まない側の頂点集合を全列挙する。
long naive(const Graph& g, const std::vector<long>& a) {
    int n = int(g.size());
    long best = std::accumulate(a.begin(), a.end(), 0L);
    for (int s = 1; s < (1 << n); ++s) {
        long cost = 0;
        for (int v = 0; v < n; ++v) {
            if (!(s >> v & 1)) continue;
            cost += a[v];
            for (auto [u, w] : g[v])
                if (!(s >> u & 1)) cost += w;
        }
        best = std::min(best, cost);
    }
    return best;
}

int main() {
    DynamicStarMinCut one(Graph(1), {0});
    one.set(0, 1L << 55);
    assert(one.min_cut() == (1L << 55));
    one.set(0, 0);
    assert(one.min_cut() == 0);

    // 中心辺を含めた最小値は、2 頂点側・単点側・全体の順に変化する。
    Graph path(3);
    add(path, 0, 1, 5);
    add(path, 1, 2, 1);
    DynamicStarMinCut cut(path, {0, 0, 100});
    assert(cut.min_cut() == 1);
    cut.set(0, 8);
    assert(cut.min_cut() == 6);
    cut.set(2, 0);
    assert(cut.min_cut() == 1);
    cut.set(0, 0);
    assert(cut.min_cut() == 0);
    cut.dump();

    std::mt19937 gen(51);
    for (int it = 0; it < 240; ++it) {
        int n = 1 + gen() % 9;
        Graph g(n);
        long scale = it % 3 == 0 ? 1'000'000'000L : 1;
        int m = gen() % (3 * n);
        for (int j = 0; j < m; ++j) add(g, gen() % n, gen() % n, scale * (gen() % 12));
        std::vector<long> a(n);
        for (auto& x : a) x = scale * (gen() % 11);
        DynamicStarMinCut ds(g, a);
        assert(ds.min_cut() == naive(g, a));
        for (int j = 0; j < 30; ++j) {
            int v = gen() % n;
            a[v] = scale * (gen() % 11);
            ds.set(v, a[v]);
            assert(ds.get(v) == a[v]);
            assert(ds.min_cut() == naive(g, a));
        }
    }
}
