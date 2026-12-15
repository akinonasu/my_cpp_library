#include "graph/frequency_table_of_tree_distance.hpp"

#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

void add_edge(Graph& g, int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

// 各頂点からの BFS で、到達できる相手だけを数える。
void check(const Graph& g) {
    int n = int(g.size());
    std::vector<long> expected(n);
    for (int s = 0; s < n; ++s) {
        std::vector<int> dist(n, -1), q{s};
        dist[s] = 0;
        for (int i = 0; i < int(q.size()); ++i) {
            int v = q[i];
            if (s < v) ++expected[dist[v]];
            for (int u : g[v]) {
                if (dist[u] != -1) continue;
                dist[u] = dist[v] + 1;
                q.push_back(u);
            }
        }
    }
    assert(frequency_table_of_tree_distance(g) == expected);
}

int main() {
    check({});
    check({{}});
    std::mt19937 rng(20261215);
    for (int t = 0; t < 1000; ++t) {
        int n = 1 + int(rng() % 50);
        Graph g(n);
        for (int v = 1; v < n; ++v) {
            if (t % 2 == 0 && rng() % 5 == 0) continue;
            add_edge(g, v, int(rng() % v));
        }
        check(g);
    }
    for (int n : {255, 256, 257, 258, 1024}) {
        Graph path(n);
        for (int v = 1; v < n; ++v) add_edge(path, v - 1, v);
        check(path);
    }

    // 長いパスの両端に多数の葉を付ける。異なる側の葉同士は畳み込みの 1 係数が 32 bit を超える。
    constexpr int m = 1025, k = 70000, n = m + 2 * k;
    Graph g(n);
    for (int v = 1; v < m; ++v) add_edge(g, v - 1, v);
    for (int v = m; v < n; ++v) add_edge(g, v, v < m + k ? 0 : m - 1);
    std::vector<long> expected(n);
    for (int d = 1; d <= m; ++d) expected[d] = m - d + 2 * k;
    expected[2] += long(k) * (k - 1);
    expected[m + 1] = long(k) * k;
    assert(frequency_table_of_tree_distance(g) == expected);
}
