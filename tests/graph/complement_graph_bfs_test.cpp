#include "graph/complement_graph_bfs.hpp"

#include "graph/bfs.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

void check(const Graph& g, const std::vector<int>& starts) {
    int n = int(g.size());
    // 小さいときだけ補グラフの辺をすべて張り、通常の BFS で照合する。
    Graph h(n);
    for (int v = 0; v < n; ++v) {
        std::vector<char> blocked(n);
        for (int u : g[v]) blocked[u] = true;
        for (int u = 0; u < n; ++u) {
            if (u != v && !blocked[u]) h[v].push_back(u);
        }
    }
    auto [dist, parent, order] = complement_graph_bfs(g, starts);
    assert(dist == bfs(h, starts));
    assert(int(parent.size()) == n);
    std::vector<char> seen(n);
    int prev = -1;
    for (int v : order) {
        assert(0 <= v && v < n && !seen[v]);
        assert(dist[v] >= 0 && prev <= dist[v]);
        seen[v] = true;
        prev = dist[v];
    }
    for (int v = 0; v < n; ++v) {
        assert(bool(seen[v]) == (dist[v] != -1));
        int p = parent[v];
        if (dist[v] <= 0) {
            assert(p == -1);
        } else {
            assert(0 <= p && p < n && dist[p] == dist[v] - 1);
            assert(std::find(h[p].begin(), h[p].end(), v) != h[p].end());
        }
    }
}

int main() {
    check({}, {});
    check(Graph(1), {0});
    check({{0, 1, 1}, {2}, {1, 2}}, {0, 0});
    assert(complement_graph_bfs(Graph(3), {}).order.empty());
    assert(complement_graph_bfs(Graph(3), {2, 2, 0}).dist == (std::vector<int>{0, 1, 0}));

    // 補グラフが一本道になり、最後の頂点だけが孤立する場合。
    Graph chain(30);
    for (int v = 0; v < 30; ++v) {
        for (int u = 0; u < 30; ++u) {
            if (u + 1 < v || v + 1 < u || u == 29 || v == 29) chain[v].push_back(u);
        }
    }
    check(chain, {0});
    check(chain, {28, 0});

    std::mt19937 rng(319);
    for (int trial = 0; trial < 2000; ++trial) {
        int n = 1 + rng() % 20;
        Graph g(n);
        std::vector<int> starts;
        for (int v = 0; v < n; ++v) {
            if (rng() % 4 == 0) starts.push_back(v);
            for (int u = 0; u < n; ++u) {
                if (int(rng() % 10) < trial % 11) g[v].push_back(u);
            }
        }
        check(g, starts);
    }

    // 禁止辺が少なく、補グラフを明示できない規模。
    constexpr int n = 200000;
    Graph g(n);
    g[0] = {n - 1};
    g[n - 1] = {0};
    auto res = complement_graph_bfs(g, 0);
    assert(int(res.order.size()) == n && res.dist[n - 1] == 2);
    int p = res.parent[n - 1];
    assert(0 < p && p < n - 1 && res.parent[p] == 0);
}
