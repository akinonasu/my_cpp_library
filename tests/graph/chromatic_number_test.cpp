#include "graph/chromatic_number.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 色の初出順を固定し、頂点ごとに既存の色か新しい色を試す。
int brute(const Graph& g) {
    int n = int(g.size()), best = n;
    std::vector<int> color(n);
    auto dfs = [&](auto&& self, int u, int used) -> void {
        if (used >= best) return;
        if (u == n) {
            best = used;
            return;
        }
        for (int c = 0; c <= used; ++c) {
            bool ok = true;
            for (int v : g[u]) {
                if (0 <= v && v < u && color[v] == c) ok = false;
            }
            if (ok) {
                color[u] = c;
                self(self, u + 1, std::max(used, c + 1));
            }
        }
    };
    dfs(dfs, 0, 0);
    return best;
}

int main() {
    assert(chromatic_number({}) == 0);
    assert(chromatic_number({{}, {1}}) == -1);
    assert(chromatic_number({{1, 1}, {0}, {}, {2}}) == 2);
    for (int n = 1; n <= 6; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            Graph g(n);
            int i = 0;
            for (int u = 0; u < n; ++u) {
                for (int v = 0; v < u; ++v) {
                    if (mask >> i++ & 1) g[u].push_back(v);
                }
            }
            assert(chromatic_number(g) == brute(g));
        }
    }
    std::mt19937 rng(20261215);
    for (int n = 7; n <= 11; ++n) {
        for (int rep = 0; rep < 80; ++rep) {
            Graph g(n);
            for (int u = 0; u < n; ++u) {
                for (int v = 0; v < u; ++v) {
                    if (int(rng() % 80) >= rep) continue;
                    g[u].push_back(v);
                    g[v].push_back(u);
                }
            }
            assert(chromatic_number(g) == brute(g));
        }
    }

    Graph complete(20), matching(20);
    for (int u = 0; u < 20; ++u) {
        for (int v = 0; v < u; ++v) complete[u].push_back(v);
        if (u % 2) matching[u].push_back(u - 1);
    }
    assert(chromatic_number(Graph(20)) == 1);
    assert(chromatic_number(matching) == 2);
    assert(chromatic_number(complete) == 20);
}
