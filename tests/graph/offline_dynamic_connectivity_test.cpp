#include "graph/connectivity/offline_dynamic_connectivity.hpp"
#include <cassert>
#include <random>
#include <vector>

int main() {
    OfflineDynamicConnectivity empty(0);
    assert(empty.solve().empty());
    empty.query_count();
    assert(empty.solve() == std::vector<int>{0});

    OfflineDynamicConnectivity one(1);
    one.add_edge(0, 0);
    assert(one.remove_edge(0, 0));
    assert(!one.remove_edge(0, 0));
    assert(one.solve().empty());
    one.query_same(0, 0);
    assert(one.solve() == std::vector<int>{1});

    // 初期辺、自己ループ、多重辺、削除と再追加、途中と最後の solve を検証。
    OfflineDynamicConnectivity dc({{1, 0, 0, 1}, {0, 0, 2}, {1}, {}});
    dc.dump();
    dc.query_count();
    assert(dc.remove_edge(0, 0));
    assert(!dc.remove_edge(0, 0));
    assert(dc.remove_edge(1, 0));
    dc.query_same(0, 2);
    dc.query_size(2);
    assert(dc.remove_edge(0, 1));
    assert(!dc.remove_edge(1, 0));
    dc.query_same(0, 2);
    dc.query_size(0);
    assert((dc.solve() == std::vector<int>{2, 1, 3, 0, 1}));
    dc.add_edge(2, 0);
    dc.add_edge(1, 0);
    assert(dc.remove_edge(1, 2));
    dc.query_same(1, 2);
    dc.query_count();
    assert((dc.solve() == std::vector<int>{2, 1, 3, 0, 1, 1, 2}));

    // 単純な隣接行列で辺の本数を管理し、各問い合わせ時に BFS で成分を再計算。
    std::mt19937 rng(20261213);
    for (int t = 0; t < 2000; ++t) {
        int n = 1 + int(rng() % 10);
        std::vector<std::vector<int>> edges(n, std::vector<int>(n));
        OfflineDynamicConnectivity graph(n);
        std::vector<int> want;
        int steps = int(rng() % 200);
        for (int i = 0; i < steps; ++i) {
            int u = int(rng() % n), v = int(rng() % n), op = int(rng() % 9);
            if (op < 3) {
                graph.add_edge(u, v);
                ++edges[u][v];
                if (u != v) ++edges[v][u];
            } else if (op < 6) {
                bool ok = graph.remove_edge(u, v);
                assert(ok == (edges[u][v] > 0));
                if (ok) {
                    --edges[u][v];
                    if (u != v) --edges[v][u];
                }
            } else {
                std::vector<int> id(n, -1), sizes;
                for (int s = 0; s < n; ++s) {
                    if (id[s] >= 0) continue;
                    std::vector<int> que{s};
                    id[s] = int(sizes.size());
                    for (int j = 0; j < int(que.size()); ++j) {
                        for (int y = 0; y < n; ++y) {
                            if (!edges[que[j]][y] || id[y] >= 0) continue;
                            id[y] = id[s];
                            que.push_back(y);
                        }
                    }
                    sizes.push_back(int(que.size()));
                }
                int qi;
                if (op == 6) {
                    qi = graph.query_same(u, v);
                    want.push_back(id[u] == id[v]);
                } else if (op == 7) {
                    qi = graph.query_size(u);
                    want.push_back(sizes[id[u]]);
                } else {
                    qi = graph.query_count();
                    want.push_back(int(sizes.size()));
                }
                assert(qi == int(want.size()) - 1);
            }
            if (i == 50) assert(graph.solve() == want);
        }
        assert(graph.solve() == want);
        assert(graph.solve() == want);
    }

    // パスを順に伸ばしてから端から切る。葉の数が 2 の冪でない大きなケース。
    const int n = 100001;
    OfflineDynamicConnectivity path(n);
    for (int v = 1; v < n; ++v) {
        path.add_edge(v - 1, v);
        path.query_size(0);
    }
    for (int v = 1; v < n; ++v) {
        assert(path.remove_edge(v, v - 1));
        path.query_count();
    }
    auto ans = path.solve();
    assert(int(ans.size()) == 2 * (n - 1));
    for (int i = 0; i < int(ans.size()); ++i) assert(ans[i] == 2 + i % (n - 1));
}
