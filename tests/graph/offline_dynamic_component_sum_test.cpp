#include <cassert>
#include <climits>
#include <cstdint>
#include <random>
#include <vector>
#include "graph/connectivity/offline_dynamic_component_sum.hpp"

int main() {
    OfflineDynamicComponentSum empty({});
    assert(empty.solve().empty());

    // 同時に加算・併合して long の範囲を超える総和、辺削除後も残る加算。
    OfflineDynamicComponentSum large({LONG_MAX, LONG_MAX, LONG_MIN});
    large.add_weight(0, LONG_MAX);
    assert(large.solve().empty());
    large.add_edge(0, 1);
    large.query_sum(1);
    large.add_weight(1, LONG_MIN);
    large.add_edge(2, 0);
    large.query_sum(2);
    large.remove_edge(0, 1);
    large.query_sum(1);
    large.query_sum(0);
    __int128_t hi = LONG_MAX;
    assert((large.solve() == std::vector<__int128_t>{3 * hi, hi - 2, -1, hi - 1}));

    // 初期辺、多重辺、自己ループ、逆向きの削除。途中の solve の後も操作を続ける。
    OfflineDynamicComponentSum g({{0, 0, 1, 1}, {0, 0, 2}, {1}, {}}, {3, -1, 5, 4});
    assert(g.remove_edge(0, 0));
    assert(!g.remove_edge(0, 0));
    assert(g.query_sum(0) == 0);
    g.add_weight(1, -7);
    assert(g.remove_edge(1, 0));
    g.dump();
    g.query_sum(0);
    g.add_edge(2, 3);
    g.add_weight(3, 9);
    g.query_sum(1);
    assert((g.solve() == std::vector<__int128_t>{7, 0, 13}));
    assert(g.remove_edge(0, 1));
    assert(!g.remove_edge(1, 0));
    g.query_sum(1);
    g.query_sum(0);
    g.add_weight(2, -10);
    assert((g.solve() == std::vector<__int128_t>{7, 0, 13, 10, 3}));
    g.add_edge(1, 0);
    g.query_sum(3);
    assert((g.solve() == std::vector<__int128_t>{7, 0, 13, 10, 3, 3}));

    // 辺の本数と頂点の値を直接管理し、各時点で BFS による総和と比較。
    std::mt19937 rng(20261214);
    for (int t = 0; t < 2000; ++t) {
        int n = 1 + int(rng() % 12);
        std::vector<std::vector<int>> edges(n, std::vector<int>(n));
        std::vector<long> a(n);
        for (long& x : a) x = int(rng() % 201) - 100;
        OfflineDynamicComponentSum graph(a);
        std::vector<__int128_t> want;
        for (int i = 0; i < 200; ++i) {
            int u = int(rng() % n), v = int(rng() % n), op = int(rng() % 8);
            if (op < 2) {
                graph.add_edge(u, v);
                ++edges[u][v];
                if (u != v) ++edges[v][u];
            } else if (op < 4) {
                bool ok = graph.remove_edge(u, v);
                assert(ok == (edges[u][v] > 0));
                if (ok) {
                    --edges[u][v];
                    if (u != v) --edges[v][u];
                }
            } else if (op < 6) {
                long x = int(rng() % 201) - 100;
                graph.add_weight(v, x);
                a[v] += x;
            } else {
                int id = graph.query_sum(v);
                assert(id == int(want.size()));
                std::vector<int> que{v};
                std::vector<char> seen(n);
                seen[v] = true;
                long sum = 0;
                for (int j = 0; j < int(que.size()); ++j) {
                    int x = que[j];
                    sum += a[x];
                    for (int y = 0; y < n; ++y) {
                        if (edges[x][y] && !seen[y]) {
                            seen[y] = true;
                            que.push_back(y);
                        }
                    }
                }
                want.push_back(sum);
            }
            if (i == 73) assert(graph.solve() == want);
        }
        assert(graph.solve() == want);
        assert(graph.solve() == want);
    }
}
