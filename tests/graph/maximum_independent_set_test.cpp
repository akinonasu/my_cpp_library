#include "graph/constraints/maximum_independent_set.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

int brute(const Graph& g) {
    int n = int(g.size()), ans = 0;
    for (unsigned s = 1; s < (1U << n); ++s) {
        if (std::popcount(s) <= ans) continue;
        bool ok = true;
        for (int u = 0; u < n && ok; ++u) {
            if (!(s >> u & 1)) continue;
            for (int v : g[u]) if (s >> v & 1) ok = false;
        }
        if (ok) ans = std::popcount(s);
    }
    return ans;
}

void check(const Graph& g, int count) {
    auto a = maximum_independent_set(g);
    assert(int(a.size()) == count && std::is_sorted(a.begin(), a.end()));
    std::vector<char> used(g.size());
    for (int v : a) {
        assert(0 <= v && v < int(g.size()) && !used[v]);
        used[v] = true;
    }
    for (int v : a) for (int u : g[v]) assert(!used[u]);
}

int main() {
    check({}, 0);
    check({{}}, 1);
    check({{0}}, 0);
    check({{0, 1}, {0, 0}, {2}, {1}}, 1);

    // 6 頂点以下の単純無向グラフを全列挙。辺は片方向だけ入れる。
    for (int n = 0; n <= 6; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            Graph g(n);
            int k = 0;
            for (int u = 0; u < n; ++u)
                for (int v = u + 1; v < n; ++v)
                    if (mask >> k++ & 1) g[u].push_back(v);
            check(g, brute(g));
        }
    }

    std::mt19937 rng(98137);
    for (int rep = 0; rep < 1000; ++rep) {
        int n = 1 + int(rng() % 13);
        Graph g(n);
        for (int i = 0; i < 2 * n; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            g[u].push_back(v);
            if (rep % 2) g[v].push_back(u);
        }
        check(g, brute(g));
    }

    Graph g(44);
    check(g, 44);
    for (int i = 0; i < 22; ++i) g[i + 22].push_back(i);
    check(g, 22);
    for (int i = 0; i < 44; ++i)
        for (int j = 0; j < i; ++j) g[i].push_back(j);
    check(g, 1);
    for (int i = 0; i < 44; ++i) g[i].push_back(i);
    check(g, 0);
}
