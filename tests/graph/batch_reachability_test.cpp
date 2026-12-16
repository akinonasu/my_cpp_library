#include "graph/batch_reachability.hpp"

#include <cassert>
#include <queue>
#include <random>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<int>>;
using Queries = std::vector<std::pair<int, int>>;

// 小さいグラフで各始点からの BFS と照合する。
void check(const Graph& g, const Queries& queries) {
    int n = int(g.size());
    std::vector<std::vector<bool>> reach(n, std::vector<bool>(n));
    for (int s = 0; s < n; ++s) {
        std::queue<int> que;
        reach[s][s] = true;
        que.push(s);
        while (!que.empty()) {
            int v = que.front();
            que.pop();
            for (int u : g[v]) {
                if (reach[s][u]) continue;
                reach[s][u] = true;
                que.push(u);
            }
        }
    }
    std::vector<bool> expected;
    for (auto [s, t] : queries) expected.push_back(reach[s][t]);
    assert(batch_reachability(g, queries) == expected);
}

int main() {
    check({}, {});
    check({{}}, {{0, 0}});
    check({{1, 1}, {0, 2}, {3}, {2, 3}, {}}, {{1, 0}, {0, 3}, {3, 1}, {4, 2}, {0, 3}, {4, 4}});

    // 独立な辺で 64 ビットの境界をまたぐ。始点を 1 つ増やすと逆向きになる。
    for (int d : {1, 63, 64, 65, 127, 128, 129}) {
        Graph g(2 * d + 1);
        Queries queries;
        for (int i = 0; i < d; ++i) {
            g[i].push_back(d + i);
            queries.emplace_back(i, d + i);
            queries.emplace_back(i, d + (i + 1) % d);
            queries.emplace_back(i, d + i % 64);
        }
        check(g, queries);
        g[2 * d].push_back(d);
        queries.emplace_back(2 * d, d);
        check(g, queries);
    }

    std::mt19937 rng(59081);
    for (int t = 0; t < 1000; ++t) {
        int n = 1 + int(rng() % 30), m = int(rng() % (3 * n));
        Graph g(n);
        for (int i = 0; i < m; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            g[u].push_back(v);
        }
        Queries queries;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) queries.emplace_back(i, j);
        check(g, queries);
    }

    // 深いグラフで終点の共通する大量のクエリを処理する。
    int n = 100000;
    Graph chain(n);
    Queries queries;
    for (int v = 1; v < n; ++v) chain[v].push_back(v - 1);
    for (int v = 0; v < n; ++v) queries.emplace_back(v, 0);
    assert(batch_reachability(chain, queries) == std::vector<bool>(n, true));
}
