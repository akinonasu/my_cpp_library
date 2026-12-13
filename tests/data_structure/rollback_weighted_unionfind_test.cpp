#include "data_structure/unionfind/rollback_weighted_unionfind.hpp"

#include <cassert>
#include <climits>
#include <cstdint>
#include <random>
#include <sstream>
#include <utility>
#include <vector>

struct Edge {
    int u, v;
    long w;
};

// 制約を両方向に張り、毎回ゼロからポテンシャルを決める。
void check(int n, const std::vector<Edge>& edges, const RollbackWeightedUnionFind& uf) {
    std::vector<std::vector<std::pair<int, __int128_t>>> g(n);
    for (auto [u, v, w] : edges) {
        g[u].push_back({v, w});
        g[v].push_back({u, -__int128_t(w)});
    }
    int count = 0;
    bool ok = true;
    std::vector<int> root(n, -1), size(n);
    std::vector<bool> conflict(n);
    std::vector<__int128_t> x(n);
    for (int s = 0; s < n; ++s) {
        if (root[s] != -1) continue;
        ++count;
        root[s] = s;
        std::vector<int> q{s};
        for (int i = 0; i < int(q.size()); ++i) {
            int u = q[i];
            for (auto [v, w] : g[u]) {
                if (root[v] == -1) {
                    root[v] = s;
                    x[v] = x[u] + w;
                    q.push_back(v);
                } else if (x[v] != x[u] + w) {
                    conflict[s] = true;
                    ok = false;
                }
            }
        }
        size[s] = int(q.size());
    }
    assert(uf.count() == count && uf.consistent() == ok && uf.snapshot() == int(edges.size()));
    for (int i = 0; i < n; ++i) {
        assert(root[uf.leader(i)] == root[i] && uf.size(i) == size[root[i]]);
        assert(uf.consistent(i) == !conflict[root[i]]);
        for (int j = 0; j < n; ++j) {
            bool connected = root[i] == root[j];
            assert(uf.same(i, j) == connected);
            auto [known, d] = uf.diff(i, j);
            assert(known == (connected && !conflict[root[i]]));
            assert(d == (known ? x[j] - x[i] : 0));
        }
    }
}

int main() {
    RollbackWeightedUnionFind empty;
    empty.rollback(0);
    check(0, {}, empty);
    RollbackWeightedUnionFind a(4);
    assert(a.merge(0, 1, LONG_MIN));
    assert(a.merge(1, 2, LONG_MIN));
    assert(a.diff(2, 0).second == -2 * __int128_t(LONG_MIN));
    int t = a.snapshot();
    assert(!a.merge(2, 0, 1));
    assert(!a.merge(0, 1, LONG_MIN));
    a.undo();
    assert(!a.consistent(1) && a.consistent(3));
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    a.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "conflict [ 0 1 2 ]\n[ 3 ]\n");
#else
    assert(out.str().empty());
#endif
    a.rollback(t);
    assert(a.consistent());
    assert(a.merge(3, 2, LONG_MIN));
    assert(a.diff(0, 3).second == LONG_MIN);
    std::mt19937 gen(712);
    for (int n = 1; n <= 15; ++n) {
        RollbackWeightedUnionFind uf(n);
        std::vector<Edge> edges;
        for (int it = 0; it < 1000; ++it) {
            if (edges.empty() || gen() % 5 < 4) {
                int u = gen() % n, v = gen() % n;
                long w = gen() % 8 == 0 ? LONG_MAX : gen() % 8 == 0 ? LONG_MIN
                                                                    : int(gen() % 9) - 4;
                edges.push_back({u, v, w});
                bool ok = uf.merge(u, v, w);
                assert(ok == uf.consistent(u));
            } else if (gen() % 2) {
                uf.undo();
                edges.pop_back();
            } else {
                int t = gen() % (edges.size() + 1);
                uf.rollback(t);
                edges.resize(t);
            }
            check(n, edges, uf);
        }
    }
}
