#include "graph/tree/tree_distance_range.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <sstream>
#include <vector>

using Graph = std::vector<std::vector<int>>;

void add_edge(Graph& g, int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

// 問い合わせごとに始点から BFS し、到達した頂点だけを足す。
long naive(const Graph& g, const std::vector<long>& a, int s, int l, int r) {
    std::vector<int> dist(g.size(), -1), q{s};
    dist[s] = 0;
    long ans = 0;
    for (int i = 0; i < int(q.size()); ++i) {
        int v = q[i];
        if (l <= dist[v] && dist[v] < r) ans += a[v];
        for (int u : g[v]) {
            if (dist[u] != -1) continue;
            dist[u] = dist[v] + 1;
            q.push_back(u);
        }
    }
    return ans;
}

int main() {
    TreeDistanceRangeSum<> empty(Graph{});
    TreeDistanceRangeSum<> t({{1}, {0, 2}, {1}, {}});
    t.add(0, 5000000000L);
    t.add(2, -7);
    t.add(3, 8);
    assert(t.sum(0, INT_MIN, INT_MAX) == 4999999993L);
    assert(t.sum(0, INT_MIN, 0) == 0 && t.sum(0, 0, 0) == 0);
    assert(t.sum(0, 1, 2) == 0 && t.sum(0, 2, 3) == -7);
    assert(t.sum(3, 0, 1) == 8 && t.sum(3, 1, INT_MAX) == 0);
    std::ostringstream out;
    auto* saved = std::cerr.rdbuf(out.rdbuf());
    empty.dump();
    t.dump();
    std::cerr.rdbuf(saved);
#ifdef LOCAL
    assert(out.str() == "[]\n[5000000000 0 -7 8]\n");
#else
    assert(out.str().empty());
#endif

    std::mt19937 rng(62183);
    std::uniform_int_distribution<long> value(-1000000000L, 1000000000L);
    for (int trial = 0; trial < 1000; ++trial) {
        int n = 1 + int(rng() % 50);
        Graph g(n);
        for (int v = 1; v < n; ++v) {
            if (trial % 4 == 0 && rng() % 4 == 0) continue;
            add_edge(g, v, trial % 4 == 1 ? 0 : int(rng() % v));
        }
        for (auto& row : g) std::shuffle(row.begin(), row.end(), rng);
        std::vector<long> a(n);
        for (auto& x : a) x = value(rng);
        TreeDistanceRangeSum<long> sums(g, a);
        for (int i = 0; i < 200; ++i) {
            int v = int(rng() % n);
            if (i % 3 == 0) {
                long x = value(rng);
                sums.add(v, x);
                a[v] += x;
            } else {
                int l = int(rng() % (n + 5)) - 2, r = int(rng() % (n + 5)) - 2;
                if (l > r) std::swap(l, r);
                assert(sums.sum(v, l, r) == naive(g, a, v, l, r));
            }
        }
    }

    // 最大長のパスの左から順に値を 0 に戻す。残るのは距離 [1, n - v) の各 1 頂点。
    constexpr int n = 100000;
    Graph path(n);
    for (int v = 1; v < n; ++v) add_edge(path, v - 1, v);
    TreeDistanceRangeSum<long> sums(path, std::vector<long>(n, -1000000000L));
    for (int v = 0; v < n; ++v) {
        sums.add(v, 1000000000L);
        int l = int(rng() % n), r = int(rng() % n);
        if (l > r) std::swap(l, r);
        ++r;
        int count = std::max(0, std::min(r, n - v) - std::max(l, 1));
        assert(sums.sum(v, l, r) == -1000000000L * count);
    }
}
