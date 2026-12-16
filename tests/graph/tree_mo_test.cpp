#include "graph/tree_mo.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

void check(const std::vector<std::vector<int>>& g, const std::vector<std::pair<int, int>>& queries) {
    int n = int(g.size());
    std::vector<char> active(n), seen(queries.size());
    auto add = [&](int v) {
        assert(0 <= v && v < n && !active[v]);
        active[v] = 1;
    };
    auto remove = [&](int v) {
        assert(0 <= v && v < n && active[v]);
        active[v] = 0;
    };
    tree_mo(g, queries, add, remove, [&](int i) {
        assert(0 <= i && i < int(queries.size()) && !seen[i]);
        seen[i] = 1;
        // 各始点から幅優先探索をやり直して、経路上の頂点集合を直接復元する。
        auto [s, t] = queries[i];
        std::vector<int> parent(n, -1), queue{s};
        parent[s] = s;
        for (int j = 0; j < int(queue.size()); ++j) {
            int u = queue[j];
            for (int v : g[u]) {
                if (parent[v] != -1) continue;
                parent[v] = u;
                queue.push_back(v);
            }
        }
        std::vector<char> expected(n);
        for (int v = t; v != s; v = parent[v]) expected[v] = 1;
        expected[s] = 1;
        assert(active == expected);
    });
    for (char visited : seen) assert(visited);
}

int main() {
    check({}, {});
    check({{}}, {});
    check({{}}, {{0, 0}, {0, 0}});
    check({{1, 2}, {0, 3, 4}, {0}, {1}, {1}}, {{3, 4}, {4, 3}, {3, 2}, {0, 4}, {1, 1}, {1, 3}, {3, 4}});

    std::mt19937 rng(477);
    for (int rep = 0; rep < 300; ++rep) {
        int n = 1 + rep % 30;
        std::vector<std::vector<int>> g(n);
        std::vector<std::pair<int, int>> queries;
        for (int v = 1; v < n; ++v) {
            int u = int(rng() % v);
            g[u].push_back(v);
            g[v].push_back(u);
        }
        for (int u = 0; u < n; ++u) {
            std::shuffle(g[u].begin(), g[u].end(), rng);
            for (int v = 0; v < n; ++v) queries.emplace_back(u, v);
        }
        std::shuffle(queries.begin(), queries.end(), rng);
        check(g, queries);
    }

    // 深い木でも呼び出しスタックを使い切らない。
    int n = 200000;
    std::vector<std::vector<int>> path(n);
    for (int v = 1; v < n; ++v) {
        path[v - 1].push_back(v);
        path[v].push_back(v - 1);
    }
    check(path, {{n - 1, 0}, {1, n / 2}, {n - 1, n - 1}, {0, 0}});
}
