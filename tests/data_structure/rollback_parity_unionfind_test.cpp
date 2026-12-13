#include "data_structure/unionfind/rollback_parity_unionfind.hpp"
#include <cassert>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using Edge = std::tuple<int, int, int>;

// 全制約を張り直し、BFS で成分を二色に塗って照合する。
void check(const RollbackParityUnionFind& uf, int n, const std::vector<Edge>& edges) {
    std::vector<std::vector<std::pair<int, int>>> g(n);
    for (auto [u, v, w] : edges) {
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    int count = 0;
    bool ok = true;
    std::vector<int> comp(n, -1), color(n), size(n);
    std::vector<bool> good(n, true);
    for (int root = 0; root < n; ++root) {
        if (comp[root] != -1) continue;
        ++count;
        std::vector<int> q{root};
        comp[root] = root;
        for (int i = 0; i < int(q.size()); ++i) {
            int u = q[i];
            for (auto [v, w] : g[u]) {
                if (comp[v] == -1) {
                    comp[v] = root;
                    color[v] = color[u] ^ w;
                    q.push_back(v);
                } else if ((color[u] ^ color[v]) != w) {
                    good[root] = false;
                    ok = false;
                }
            }
        }
        size[root] = int(q.size());
    }
    assert(uf.snapshot() == int(edges.size()) && uf.count() == count && uf.consistent() == ok);
    for (int u = 0; u < n; ++u) {
        assert(uf.size(u) == size[comp[u]] && uf.consistent(u) == good[comp[u]]);
        assert(uf.leader(uf.leader(u)) == uf.leader(u));
        for (int v = 0; v < n; ++v) {
            bool same = comp[u] == comp[v];
            assert(uf.same(u, v) == same);
            int want = same && good[comp[u]] ? (color[u] ^ color[v]) : -1;
            assert(uf.parity(u, v) == want);
        }
    }
}

int main() {
    RollbackParityUnionFind empty;
    empty.rollback(0);
    check(empty, 0, {});
    RollbackParityUnionFind uf(5);
    uf.merge(0, 1, 1);
    uf.merge(2, 3, 0);
    int t = uf.snapshot();
    assert(!uf.merge(0, 1, 0) && !uf.merge(2, 2, 1));
    assert(!uf.merge(2, 1, 1) && uf.parity(0, 3) == -1 && uf.consistent(4));
    uf.dump();
    uf.undo();
    assert(!uf.consistent(0) && !uf.consistent(2));
    uf.rollback(t);
    assert(uf.consistent() && uf.parity(2, 3) == 0 && uf.parity(0, 2) == -1);

    std::mt19937 gen(38291);
    for (int rep = 0; rep < 500; ++rep) {
        int n = 1 + int(gen() % 12);
        RollbackParityUnionFind d(n);
        std::vector<Edge> edges;
        for (int step = 0; step < 100; ++step) {
            if (edges.empty() || gen() % 3) {
                int u = int(gen() % n), v = int(gen() % n), w = int(gen() % 2);
                edges.emplace_back(u, v, w);
                bool ok = d.merge(u, v, w);
                assert(ok == d.consistent(u));
            } else if (gen() % 2) {
                edges.pop_back();
                d.undo();
            } else {
                int k = int(gen() % (edges.size() + 1));
                edges.resize(k);
                d.rollback(k);
            }
            check(d, n, edges);
        }
    }
    constexpr int n = 200000;
    RollbackParityUnionFind big(n);
    for (int i = 1; i < n; ++i) big.merge(i, i - 1, 1);
    assert(big.count() == 1 && big.parity(n - 1, 0) == 1);
    big.rollback(0);
    assert(big.count() == n && !big.same(0, 1));
}
