#include "graph/dag/count_topological_orders.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

long brute(const Graph& g) {
    int n = int(g.size());
    std::vector<int> pos(n);
    std::iota(pos.begin(), pos.end(), 0);
    long ans = 0;
    do {
        bool ok = true;
        for (int u = 0; u < n && ok; ++u)
            for (int v : g[u])
                if (pos[u] >= pos[v]) ok = false;
        ans += ok;
    } while (std::next_permutation(pos.begin(), pos.end()));
    return ans;
}

int main() {
    assert(count_topological_orders({}) == 1);
    assert(count_topological_orders({{}}) == 1);
    assert(count_topological_orders({{0}}) == 0);
    assert(count_topological_orders({{1}, {0}}) == 0);
    assert(count_topological_orders({{2, 2}, {2}, {3}, {}}) == 2);

    // 4 頂点以下の自己ループなしの全有向グラフ。
    for (int n = 0; n <= 4; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1))); ++mask) {
            Graph g(n);
            int k = 0;
            for (int u = 0; u < n; ++u)
                for (int v = 0; v < n; ++v)
                    if (u != v && (mask >> k++ & 1)) g[u].push_back(v);
            assert(count_topological_orders(g) == brute(g));
        }
    }

    std::mt19937 rng(8302);
    for (int rep = 0; rep < 800; ++rep) {
        int n = 1 + int(rng() % 7);
        Graph g(n);
        for (int i = 0; i < n * 2; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            if (rep % 2 || u < v) g[u].push_back(v);
        }
        assert(count_topological_orders(g) == brute(g));
    }

    Graph g(20);
    assert(count_topological_orders(g) == 2'432'902'008'176'640'000L);
    for (int i = 1; i < 20; ++i) g[i - 1].push_back(i);
    assert(count_topological_orders(g) == 1);
    g[19].push_back(0);
    assert(count_topological_orders(g) == 0);
}
