#include "graph/spanning_tree/minimum_arborescence.hpp"
#include <cassert>
#include <climits>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<std::pair<int, long>>>;
using Result = std::pair<bool, __int128_t>;

// 各頂点の入辺を全列挙し、全ての親列が根へ到達するかを直接調べる。
Result brute(const Graph& g, int root) {
    int n = int(g.size());
    Graph in(n);
    for (int u = 0; u < n; ++u)
        for (auto [v, w] : g[u])
            if (u != v) in[v].emplace_back(u, w);
    Result ans{false, 0};
    std::vector<int> parent(n);
    auto dfs = [&](auto&& self, int v, __int128_t cost) -> void {
        if (v == n) {
            for (int u = 0; u < n; ++u) {
                int x = u;
                for (int i = 0; i < n && x != root; ++i) x = parent[x];
                if (x != root) return;
            }
            if (!ans.first || cost < ans.second) ans = {true, cost};
        } else if (v == root) {
            self(self, v + 1, cost);
        } else {
            for (auto [u, w] : in[v]) {
                parent[v] = u;
                self(self, v + 1, cost + w);
            }
        }
    };
    dfs(dfs, 0, 0);
    return ans;
}

int main() {
    assert(minimum_arborescence({}, 0) == Result(false, 0));
    assert(minimum_arborescence({{{0, LONG_MIN}}}, 0) == Result(true, 0));
    assert(minimum_arborescence({{}, {{2, -1}}, {{1, -1}}}, 0) == Result(false, 0));

    // 2 つの閉路を縮約するとさらに閉路ができる。
    Graph nested{{{1, 9}}, {{2, -3}}, {{1, -2}, {3, 1}}, {{4, -1}}, {{3, -1}, {1, 2}}};
    assert(minimum_arborescence(nested, 0) == Result(true, 6));
    Graph extreme{{{1, LONG_MAX}}, {{2, LONG_MIN}}, {{1, LONG_MIN}}};
    assert(minimum_arborescence(extreme, 0) == Result(true, -1));
    for (long w : {LONG_MIN, LONG_MAX})
        assert(minimum_arborescence({{{1, w}, {2, w}}, {}, {}}, 0) == Result(true, 2 * __int128_t(w)));

    // 4 頂点以下の単純有向グラフと根の全組合せ。
    for (int n = 1; n <= 4; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1))); ++mask) {
            Graph g(n);
            int k = 0;
            for (int u = 0; u < n; ++u)
                for (int v = 0; v < n; ++v)
                    if (u != v && (mask >> k++ & 1)) g[u].emplace_back(v, (u * 3 + v) % 5 - 2);
            for (int r = 0; r < n; ++r) assert(minimum_arborescence(g, r) == brute(g, r));
        }
    }

    std::mt19937 rng(8801);
    for (int rep = 0; rep < 2000; ++rep) {
        int n = 1 + int(rng() % 7), root = int(rng() % n);
        Graph g(n);
        for (int i = 0; i < 3 * n; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            long w = long(rng() % 17) - 8;
            if (rep % 3 == 0) w = w < 0 ? LONG_MIN - w : LONG_MAX - w;
            g[u].emplace_back(v, w);
        }
        assert(minimum_arborescence(g, root) == brute(g, root));
    }

    Graph chain(100000);
    for (int i = 1; i < int(chain.size()); ++i) chain[i].emplace_back(i - 1, -1);
    assert(minimum_arborescence(chain, 99999) == Result(true, -99999));
}
