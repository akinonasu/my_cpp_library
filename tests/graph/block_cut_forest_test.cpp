#include "graph/connectivity/block_cut_forest.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;
void add(Graph& g, int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

void check(const Graph& g) {
    int n = int(g.size());
    std::vector<int> adj(n);
    for (int v = 0; v < n; ++v)
        for (int u : g[v]) adj[v] |= 1 << u;

    // どの 1 頂点を消しても連結な誘導部分グラフのうち、包含極大な頂点集合を列挙する。
    std::vector<char> connected(1 << n);
    connected[0] = true;
    for (int s = 1; s < (1 << n); ++s) {
        int seen = 0, rest = s & -s;
        while (rest) {
            int v = std::countr_zero(unsigned(rest));
            seen |= 1 << v;
            rest = (rest | adj[v]) & s & ~seen;
        }
        connected[s] = (seen == s);
    }
    std::vector<int> want;
    for (int s = (1 << n) - 1; s > 0; --s) {
        bool ok = connected[s];
        for (int t : want)
            if ((s & t) == s) ok = false;
        for (int v = 0; v < n; ++v)
            if ((s >> v & 1) && !connected[s ^ (1 << v)]) ok = false;
        if (ok) want.push_back(s);
    }

    auto res = block_cut_forest(g);
    assert(res.blocks.size() == want.size());
    assert(res.forest.size() == g.size() + want.size());
    Graph forest(res.forest.size());
    std::vector<int> got;
    for (int i = 0; i < int(res.blocks.size()); ++i) {
        int s = 0;
        for (int v : res.blocks[i]) {
            assert(0 <= v && v < n && !(s >> v & 1));
            s |= 1 << v;
            add(forest, v, n + i);
        }
        got.push_back(s);
    }
    std::sort(got.begin(), got.end());
    std::reverse(want.begin(), want.end());
    assert(got == want);
    assert(res.forest == forest);
    std::vector<int> cuts;
    for (int v = 0; v < n; ++v)
        if (forest[v].size() >= 2) cuts.push_back(v);
    assert(res.articulation_points == cuts);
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
    std::mt19937 rng(45219);
    for (int rep = 0; rep < 2000; ++rep) {
        int n = 1 + int(rng() % 10), m = int(rng() % (3 * n + 1));
        Graph g(n);
        for (int i = 0; i < m; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            add(g, u, v);
        }
        for (auto& adj : g) std::shuffle(adj.begin(), adj.end(), rng);
        check(g);
    }
    constexpr int n = 200000;
    Graph g(n);
    for (int i = 1; i < n; ++i) add(g, i - 1, i);
    auto res = block_cut_forest(g);
    assert(res.blocks.size() == n - 1 && res.forest.size() == 2 * n - 1);
    assert(res.articulation_points.size() == n - 2);
}
