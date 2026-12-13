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

// 更新ごとに始点から BFS し、到達した頂点を直接更新する。
void naive_add(const Graph& g, std::vector<long>& a, int s, int l, int r, long x) {
    std::vector<int> dist(g.size(), -1), q{s};
    dist[s] = 0;
    for (int i = 0; i < int(q.size()); ++i) {
        int v = q[i];
        if (l <= dist[v] && dist[v] < r) a[v] += x;
        for (int u : g[v]) {
            if (dist[u] != -1) continue;
            dist[u] = dist[v] + 1;
            q.push_back(u);
        }
    }
}

int main() {
    TreeDistanceRangeAdd<> empty(Graph{});
    TreeDistanceRangeAdd<> t({{1}, {0, 2}, {1}, {}});
    t.add(0, INT_MIN, INT_MAX, 5000000000L);
    t.add(2, INT_MIN, 0, 3);
    t.add(1, 1, 1, 4);
    t.add(0, 1, 2, -7);
    t.add(3, 0, 1, 8);
    assert(t.get(0) == 5000000000L && t.get(1) == 4999999993L);
    assert(t.get(2) == 5000000000L && t.get(3) == 8);
    std::ostringstream out;
    auto* saved = std::cerr.rdbuf(out.rdbuf());
    empty.dump();
    t.dump();
    std::cerr.rdbuf(saved);
#ifdef LOCAL
    assert(out.str() == "[]\n[5000000000 4999999993 5000000000 8]\n");
#else
    assert(out.str().empty());
#endif

    std::mt19937 rng(64937);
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
        TreeDistanceRangeAdd<long> tree(g, a);
        for (int i = 0; i < 100; ++i) {
            int s = int(rng() % n);
            int l = int(rng() % (n + 5)) - 2, r = int(rng() % (n + 5)) - 2;
            if (l > r) std::swap(l, r);
            long x = value(rng);
            tree.add(s, l, r, x);
            naive_add(g, a, s, l, r, x);
            for (int v = 0; v < n; ++v) assert(tree.get(v) == a[v]);
        }
    }

    // 最大長のパスでは左右の区間を差分配列に加算し、最後に全頂点を照合する。
    constexpr int n = 100000;
    Graph path(n);
    for (int v = 1; v < n; ++v) add_edge(path, v - 1, v);
    TreeDistanceRangeAdd<long> tree(path);
    std::vector<long> diff(n + 1);
    for (int v = 0; v < n; ++v) {
        int l = int(rng() % n), r = int(rng() % n);
        if (l > r) std::swap(l, r);
        ++r;
        long x = value(rng);
        tree.add(v, l, r, x);
        diff[std::min(n, v + l)] += x;
        diff[std::min(n, v + r)] -= x;
        diff[std::max(0, v - r + 1)] += x;
        diff[std::max(0, v - std::max(1, l) + 1)] -= x;
    }
    long sum = 0;
    for (int v = 0; v < n; ++v) {
        sum += diff[v];
        assert(tree.get(v) == sum);
    }
}
