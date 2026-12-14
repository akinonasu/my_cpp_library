#include "graph/directed_mst.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<std::pair<int, long>>>;
using Wide = __int128_t;

// 各頂点への入辺の全組合せを調べ、親をたどると必ず根に着くものだけを数える。
std::pair<bool, Wide> brute(const Graph& g, int root) {
    int n = int(g.size());
    Graph in(n);
    for (int u = 0; u < n; ++u)
        for (auto [v, w] : g[u])
            if (u != v) in[v].emplace_back(u, w);
    std::vector<int> parent(n, root);
    std::pair<bool, Wide> best{};
    auto dfs = [&](auto&& self, int v, Wide cost) -> void {
        if (v < n) {
            if (v == root) return self(self, v + 1, cost);
            for (auto [u, w] : in[v]) {
                parent[v] = u;
                self(self, v + 1, cost + w);
            }
            return;
        }
        for (int s = 0; s < n; ++s) {
            int x = s;
            for (int i = 0; i < n && x != root; ++i) x = parent[x];
            if (x != root) return;
        }
        if (!best.first || cost < best.second) best = {true, cost};
    };
    dfs(dfs, 0, 0);
    return best;
}

void check(const Graph& g, int root) {
    auto [ok, cost] = brute(g, root);
    auto ans = directed_mst(g, root);
    assert(ok == !ans.parent.empty() && ans.cost == cost);
    if (!ok) {
        assert(ans.edge_index.empty());
        return;
    }
    int n = int(g.size());
    assert(int(ans.parent.size()) == n && int(ans.edge_index.size()) == n);
    assert(ans.parent[root] == root && ans.edge_index[root] == -1);
    Wide sum = 0;
    for (int v = 0; v < n; ++v) {
        if (v == root) continue;
        int u = ans.parent[v], e = ans.edge_index[v];
        assert(0 <= u && u < n && 0 <= e && e < int(g[u].size()));
        assert(g[u][e].first == v);
        sum += g[u][e].second;
        int x = v;
        for (int i = 0; i < n && x != root; ++i) x = ans.parent[x];
        assert(x == root);
    }
    assert(sum == ans.cost);
}

int main() {
    assert(directed_mst({}, 0).parent.empty());
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    check({{{1, hi}, {2, hi}, {1, hi - 1}}, {{2, lo}}, {{1, lo}}}, 0);
    check({{{1, lo}, {2, lo}}, {{1, lo}}, {}}, 0);
    check({{{1, hi}, {2, hi}}, {}, {}}, 0);

    // 4 頂点以下の全単純有向グラフ。複数閉路、同値な選択、到達不能も含む。
    for (int n = 1; n <= 4; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1))); ++mask) {
            Graph g(n);
            int bit = 0;
            for (int u = 0; u < n; ++u) {
                for (int v = 0; v < n; ++v) {
                    if (u == v) continue;
                    if (mask >> bit & 1) g[u].emplace_back(v, (u + 2 * v) % 3 - 1);
                    ++bit;
                }
            }
            for (int root = 0; root < n; ++root) check(g, root);
        }
    }

    std::mt19937 rng(4321);
    for (int t = 0; t < 3000; ++t) {
        int n = 1 + rng() % 7;
        Graph g(n);
        for (int v = 0; v < n; ++v) {
            int m = rng() % 5;
            for (int j = 0; j < m; ++j) {
                long w = int(rng() % 9) - 4;
                if (t % 5 == 0) w = rng() % 2 ? lo : hi;
                g[rng() % n].emplace_back(v, w);
            }
        }
        check(g, rng() % n);
    }

    // 1 と 2 の閉路を縮約するたびに次の頂点と閉路を作る。再帰の深さにも注意する。
    int n = 100001;
    Graph g(n);
    g[0].emplace_back(1, n);
    for (int v = 2; v < n; ++v) {
        g[v].emplace_back(1, v);
        g[1].emplace_back(v, 0);
    }
    auto ans = directed_mst(g, 0);
    assert(ans.cost == n && ans.parent[1] == 0);
    for (int v = 2; v < n; ++v) assert(ans.parent[v] == 1);
}
