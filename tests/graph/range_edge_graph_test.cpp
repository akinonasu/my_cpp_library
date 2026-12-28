#include "graph/range_edge_graph.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <sstream>
#include <vector>

#include "graph/dijkstra.hpp"

int main() {
    RangeEdgeGraph empty(0);
    empty.add_range_to_range(0, 0, 0, 0, 5);
    assert(empty.graph().empty());

    using Graph = std::vector<std::vector<std::pair<int, long>>>;
    assert(RangeEdgeGraph(Graph{}).graph().empty());
    RangeEdgeGraph initial(Graph{{{1, 9000000000L}, {1, 7000000000L}}, {{1, 1}}, {}, {}});
    initial.add_point_to_range(1, 2, 4, 5);
    auto from_zero = dijkstra(initial.graph(), 0);
    assert(from_zero[2] == 7000000005L && from_zero[3] == 7000000005L);
    assert(dijkstra(initial.graph(), 1)[0] == -1);

    RangeEdgeGraph one(1);
    one.add_range_to_point(0, 1, 0, 13);
    one.add_point_to_range(0, 1, 1, 2);
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    one.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "0: (0, 13)\n");
#else
    assert(out.str().empty());
#endif

    RangeEdgeGraph g(9);
    g.add_point_to_range(0, 2, 5, 7000000000L);
    g.add_range_to_range(3, 5, 5, 7, 11);
    g.add_range_to_point(5, 8, 8, 3);
    g.add_edge(8, 7, 2);
    auto dist = dijkstra(g.graph(), 0);
    dist.resize(9);
    assert((dist == std::vector<long>{0, -1, 7000000000L, 7000000000L, 7000000000L, 7000000011L, 7000000011L, 7000000016L, 7000000014L}));
    assert(dijkstra(g.graph(), 2)[8] == -1);
    assert(dijkstra(g.graph(), 8)[0] == -1);

    // すべての有向辺を展開したグラフで Floyd-Warshall を行い、元の頂点同士の距離を照合する。
    std::mt19937 rng(7201);
    constexpr long inf = std::numeric_limits<long>::max() / 4;
    for (int trial = 0; trial < 500; ++trial) {
        int n = 1 + rng() % 13;
        RangeEdgeGraph compressed(n);
        std::vector<std::vector<long>> d(n, std::vector<long>(n, inf));
        for (int i = 0; i < n; ++i) d[i][i] = 0;
        int q = rng() % 30;
        while (q--) {
            int a = rng() % (n + 1), b = rng() % (n + 1), c = rng() % (n + 1), e = rng() % (n + 1);
            if (a > b) std::swap(a, b);
            if (c > e) std::swap(c, e);
            int type = rng() % 4;
            if (!(type & 1)) {
                a = rng() % n;
                b = a + 1;
            }
            if (!(type & 2)) {
                c = rng() % n;
                e = c + 1;
            }
            long w = rng() % 20;
            if (type == 0) compressed.add_edge(a, c, w);
            if (type == 1) compressed.add_range_to_point(a, b, c, w);
            if (type == 2) compressed.add_point_to_range(a, c, e, w);
            if (type == 3) compressed.add_range_to_range(a, b, c, e, w);
            for (int i = a; i < b; ++i) {
                for (int j = c; j < e; ++j) d[i][j] = std::min(d[i][j], w);
            }
        }
        for (int k = 0; k < n; ++k) {
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
            }
        }
        for (int i = 0; i < n; ++i) {
            auto actual = dijkstra(compressed.graph(), i);
            for (int j = 0; j < n; ++j) assert(actual[j] == (d[i][j] == inf ? -1 : d[i][j]));
        }
    }
}
