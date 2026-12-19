#include "graph/lowlink.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using Edges = std::vector<std::pair<int, int>>;
using Graph = std::vector<std::vector<int>>;

void check(int n, const Edges& edges) {
    Graph g(n);
    for (auto [u, v] : edges) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    // 辺を 1 本ずつ実際に除き、残った辺による到達可能性だけで橋を判定する。
    int m = int(edges.size());
    auto labels = [&](const std::vector<char>& removed) {
        std::vector<int> id(n);
        std::iota(id.begin(), id.end(), 0);
        for (int i = 0; i < m; ++i) {
            if (removed[i]) continue;
            auto [u, v] = edges[i];
            int a = id[u], b = id[v];
            for (int& x : id)
                if (x == b) x = a;
        }
        return id;
    };
    std::vector<char> removed(m), bridge(m);
    for (int i = 0; i < m; ++i) {
        removed[i] = true;
        auto id = labels(removed);
        auto [u, v] = edges[i];
        bridge[i] = id[u] != id[v];
        removed[i] = false;
    }
    auto id = labels(bridge);
    int k = 0;
    for (int v = 0; v < n; ++v) k += id[v] == v;

    const auto res = lowlink(g);
    auto got = res.bridge_forest();
    assert(int(got.size()) == k);
    for (int v = 0; v < n; ++v) {
        assert(0 <= res.component[v] && res.component[v] < k);
        for (int u = 0; u < v; ++u)
            assert((res.component[u] == res.component[v]) == (id[u] == id[v]));
    }
    Graph want(k);
    for (int i = 0; i < m; ++i) {
        if (!bridge[i]) continue;
        auto [u, v] = edges[i];
        int a = res.component[u], b = res.component[v];
        want[a].push_back(b);
        want[b].push_back(a);
    }
    for (int i = 0; i < k; ++i) {
        std::sort(got[i].begin(), got[i].end());
        std::sort(want[i].begin(), want[i].end());
    }
    assert(got == want);
}

int main() {
    // 各頂点対（自己ループを含む）に辺が 0, 1, 2 本ある全グラフ。
    for (int n = 0; n <= 3; ++n) {
        int cases = 1;
        for (int i = 0; i < n * (n + 1) / 2; ++i) cases *= 3;
        for (int mask = 0; mask < cases; ++mask) {
            Edges edges;
            int t = mask;
            for (int u = 0; u < n; ++u)
                for (int v = u; v < n; ++v, t /= 3)
                    for (int c = t % 3; c > 0; --c) edges.emplace_back(u, v);
            check(n, edges);
        }
    }

    std::mt19937 rng(180421);
    for (int rep = 0; rep < 3000; ++rep) {
        int n = 1 + int(rng() % 9), m = int(rng() % (3 * n + 1));
        Edges edges;
        for (int i = 0; i < m; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            edges.emplace_back(u, v);
        }
        check(n, edges);
    }
}
