#include <cassert>
#include <random>
#include <utility>
#include <vector>
#include "data_structure/unionfind/unionfind.hpp"
#include "graph/incremental_scc.hpp"

// 各時刻で推移閉包を求め直し、各辺の答えと Union-Find から復元した成分の両方を比較する。
void check(int n, const std::vector<std::pair<int, int>>& edges) {
    int m = int(edges.size());
    auto time = incremental_scc(n, edges);
    assert(int(time.size()) == m);
    std::vector<int> want(m, -1);
    UnionFind uf(n);
    std::vector<std::vector<char>> graph(n, std::vector<char>(n));
    for (int i = 0; i < n; ++i) graph[i][i] = 1;
    for (int t = 0; t < m; ++t) {
        graph[edges[t].first][edges[t].second] = 1;
        auto reach = graph;
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    reach[i][j] |= reach[i][k] & reach[k][j];
        for (int i = 0; i <= t; ++i) {
            auto [u, v] = edges[i];
            if (want[i] == -1 && reach[v][u]) want[i] = t;
            if (time[i] == t) uf.merge(u, v);
        }
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                assert(uf.same(i, j) == (reach[i][j] && reach[j][i]));
    }
    assert(time == want);
}

int main() {
    check(0, {});
    check(1, {{0, 0}, {0, 0}});
    check(5, {{0, 1}, {1, 2}, {0, 1}, {2, 3}});
    // 二つの成分を縮約したあとにさらに閉路ができ、既存の成分内にも辺が追加される。
    check(5, {{0, 1}, {2, 3}, {1, 0}, {3, 2}, {1, 2}, {3, 4}, {3, 0}, {0, 3}});
    std::mt19937 rng(20261215);
    for (int t = 0; t < 2000; ++t) {
        int n = 1 + int(rng() % 9), m = int(rng() % 36);
        std::vector<std::pair<int, int>> edges(m);
        for (auto& [u, v] : edges) {
            u = int(rng() % n);
            v = int(rng() % n);
        }
        check(n, edges);
    }

    // DFS が深い一本道を最後の 1 辺で閉じる。
    int n = 100000;
    std::vector<std::pair<int, int>> cycle;
    for (int i = 0; i < n; ++i) cycle.emplace_back(i, (i + 1) % n);
    assert(incremental_scc(n, cycle) == std::vector<int>(n, n - 1));
}
