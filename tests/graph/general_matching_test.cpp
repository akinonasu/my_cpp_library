#include "graph/matching/general_matching.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<int>>;
void add(Graph& g, int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

// 最小の未処理頂点を残すか、どれか 1 頂点と組にする。
void check(const Graph& g) {
    int n = int(g.size());
    std::vector<int> dp(1 << n);
    for (int s = 1; s < int(dp.size()); ++s) {
        int v = std::countr_zero(unsigned(s));
        int t = s ^ (1 << v);
        dp[s] = dp[t];
        for (int u : g[v])
            if (t >> u & 1) dp[s] = std::max(dp[s], 1 + dp[t ^ (1 << u)]);
    }
    auto pairs = general_matching(g);
    assert(int(pairs.size()) == dp.back());
    std::vector<char> used(n);
    int last = -1;
    for (auto [u, v] : pairs) {
        assert(last < u && u < v && v < n);
        assert(!used[u] && !used[v]);
        assert(std::find(g[u].begin(), g[u].end(), v) != g[u].end());
        used[u] = used[v] = true;
        last = u;
    }
}

int main() {
    for (int n = 0; n <= 6; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            Graph g(n);
            int k = 0;
            for (int v = 0; v < n; ++v)
                for (int u = 0; u < v; ++u)
                    if (mask >> k++ & 1) add(g, u, v);
            check(g);
        }
    }

    std::mt19937 rng(56873);
    for (int rep = 0; rep < 2000; ++rep) {
        int n = 1 + int(rng() % 12), m = int(rng() % (n * n + 1));
        Graph g(n);
        for (int i = 0; i < m; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            add(g, u, v);
        }
        for (auto& adj : g) std::shuffle(adj.begin(), adj.end(), rng);
        check(g);
    }
    Graph g(401);
    for (int i = 0; i < 401; ++i)
        for (int j = 0; j < i; ++j) add(g, i, j);
    assert(general_matching(g).size() == 200);
}
