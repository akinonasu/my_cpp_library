#include "graph/st_numbering.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

void add_edge(Graph& g, int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

// 自分より小さい隣・大きい隣をたどって、全頂点から両端まで行けるか。
bool valid(const Graph& g, const std::vector<int>& p) {
    int n = int(g.size());
    for (int v = 0; v < n; ++v) {
        bool smaller = p[v] == 0, larger = p[v] == n - 1;
        for (int u : g[v]) {
            smaller |= p[u] < p[v];
            larger |= p[v] < p[u];
        }
        if (!smaller || !larger) return false;
    }
    return true;
}

void check(const Graph& g) {
    int n = int(g.size());
    std::vector<std::vector<bool>> possible(n, std::vector<bool>(n));
    std::vector<int> rank(n);
    std::iota(rank.begin(), rank.end(), 0);
    do {
        if (valid(g, rank)) {
            int s = int(std::find(rank.begin(), rank.end(), 0) - rank.begin());
            int t = int(std::find(rank.begin(), rank.end(), n - 1) - rank.begin());
            possible[s][t] = true;
        }
    } while (std::next_permutation(rank.begin(), rank.end()));

    for (int s = 0; s < n; ++s) {
        for (int t = 0; t < n; ++t) {
            if (s == t) continue;
            auto [ok, p] = st_numbering(g, s, t);
            assert(ok == possible[s][t]);
            if (!ok) {
                assert(p.empty());
                continue;
            }
            assert(int(p.size()) == n && p[s] == 0 && p[t] == n - 1);
            assert(valid(g, p));
            std::sort(p.begin(), p.end());
            for (int v = 0; v < n; ++v) assert(p[v] == v);
        }
    }
}

int main() {
    // 非連結・孤立点・辺 st の有無を含む全単純グラフ、全順列、全端点対。
    for (int n = 2; n <= 5; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            Graph g(n);
            int bit = 0;
            for (int u = 0; u < n; ++u) {
                for (int v = u + 1; v < n; ++v) {
                    if ((mask >> bit++) & 1) add_edge(g, u, v);
                }
            }
            check(g);
        }
    }
    std::mt19937 rng(20261215);
    for (int rep = 0; rep < 200; ++rep) {
        int n = 2 + int(rng() % 6), m = int(rng() % 24);
        Graph g(n);
        for (int i = 0; i < m; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            if (u != v) add_edge(g, u, v);
        }
        check(g);
    }

    constexpr int n = 200000;
    Graph path(n);
    for (int i = 1; i < n; ++i) add_edge(path, i - 1, i);
    auto [ok, p] = st_numbering(path, 0, n - 1);
    assert(ok);
    for (int v = 0; v < n; ++v) assert(p[v] == v);
    assert(!st_numbering(path, 0, n - 2).first);
}
