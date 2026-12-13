#include "graph/dag/dag_path_cover.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 出発点を変えて全パスを列挙し、その頂点集合で分割する最少本数を求める。
int brute(const Graph& g) {
    int n = int(g.size());
    std::vector<int> dp(1 << n, n);
    dp[0] = 0;
    auto dfs = [&](auto& self, int v, int mask) -> void {
        mask |= 1 << v;
        dp[mask] = 1;
        for (int u : g[v]) self(self, u, mask);
    };
    for (int v = 0; v < n; ++v) dfs(dfs, v, 0);
    for (int s = 1; s < (1 << n); ++s) {
        for (int t = (s - 1) & s; t; t = (t - 1) & s) dp[s] = std::min(dp[s], dp[t] + dp[s ^ t]);
    }
    return dp.back();
}

void check(const Graph& g, int expected) {
    auto [ok, paths] = dag_path_cover(g);
    assert(ok && int(paths.size()) == expected);
    std::vector<int> seen(g.size());
    int first = -1;
    for (const auto& path : paths) {
        assert(!path.empty() && first < path.front());
        first = path.front();
        int prev = -1;
        for (int v : path) {
            assert(0 <= v && v < int(g.size()) && !seen[v]);
            seen[v] = 1;
            if (prev != -1) assert(std::find(g[prev].begin(), g[prev].end(), v) != g[prev].end());
            prev = v;
        }
    }
    assert(std::count(seen.begin(), seen.end(), 1) == int(g.size()));
}

int main() {
    check({}, 0);
    check({{}, {}, {}}, 3);
    check({{2, 2}, {2}, {3, 4}, {}, {}}, 3); // 連続する頂点には直接の辺が必要。
    for (const auto& g : std::vector<Graph>{{{0}}, {{1}, {2}, {0}}, {{1}, {}, {3}, {2}}}) {
        auto [ok, paths] = dag_path_cover(g);
        assert(!ok && paths.empty());
    }

    for (int mask = 0; mask < (1 << 10); ++mask) {
        Graph g(5);
        int k = 0;
        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < i; ++j)
                if ((mask >> k++) & 1) g[i].push_back(j);
        check(g, brute(g));
    }
    std::mt19937 rng(6247);
    for (int t = 0; t < 1000; ++t) {
        int n = 1 + int(rng() % 8);
        Graph g(n);
        std::vector<int> ids(n);
        std::iota(ids.begin(), ids.end(), 0);
        std::shuffle(ids.begin(), ids.end(), rng);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (rng() % 2) g[ids[i]].push_back(ids[j]);
                if (rng() % 5 == 0) g[ids[i]].push_back(ids[j]);
            }
        }
        check(g, brute(g));
    }
    Graph chain(200000);
    for (int i = 1; i < int(chain.size()); ++i) chain[i].push_back(i - 1);
    check(chain, 1);
}
