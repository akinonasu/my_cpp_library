#include "data_structure/unionfind/unionfind.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <vector>

int main() {
    assert(UnionFind(std::vector<std::vector<int>>{}).count() == 0);
    UnionFind edges(5, {{2, 1}, {0, 1}, {0, 2}, {3, 3}});
    assert(edges.count() == 3 && edges.leader(0) == 2 && edges.size(1) == 3);
    UnionFind graph(std::vector<std::vector<int>>{{1, 2}, {2, 0}, {1, 0}, {3, 3}, {}});
    assert(graph.count() == 3 && graph.same(1, 2) && !graph.same(0, 3));
    assert(graph.merge(3, 4) && graph.size(4) == 2);

    // merge のメンバ関数ポインタは型を明示しなくても従来どおり取得できる。
    auto merge = &UnionFind::merge;
    UnionFind uf(4);
    assert((uf.*merge)(1, 2));
    assert(!(uf.*merge)(2, 1));
    int calls = 0;
    auto report = [&](int root, int absorbed) {
        ++calls;
        assert(root == 1 && absorbed == 0);
        assert(uf.count() == 2 && uf.size(0) == 3 && uf.leader(0) == root);
    };
    assert(uf.merge_with(0, 2, report));
    assert(!uf.merge_with(1, 0, report));
    assert(!uf.merge_with(3, 3, report));
    assert(calls == 1);
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    uf.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[0 1 2]\n[3]\n");
#else
    assert(out.str().empty());
#endif

    // 成分番号を全頂点に直接書き込む方法と比較し、根の選択・通知時点・集計を確認する。
    std::mt19937 rng(420);
    for (int trial = 0; trial < 500; ++trial) {
        int n = 1 + int(rng() % 30);
        UnionFind dsu(n);
        std::vector<int> group(n), sum(n);
        std::iota(group.begin(), group.end(), 0);
        std::iota(sum.begin(), sum.end(), 1);
        int components = n;
        for (int i = 0; i < 4 * n; ++i) {
            int u = rng() % n, v = rng() % n;
            int x = group[u], y = group[v];
            int sx = std::count(group.begin(), group.end(), x);
            int sy = std::count(group.begin(), group.end(), y);
            if (sx < sy) std::swap(x, y);
            int notified = 0;
            bool merged = dsu.merge_with(u, v, [&](int root, int absorbed) {
                ++notified;
                assert(root == x && absorbed == y);
                assert(dsu.leader(absorbed) == root && dsu.size(root) == sx + sy);
                assert(dsu.count() == components - 1);
                sum[root] += sum[absorbed];
            });
            assert(merged == (x != y) && notified == int(merged));
            if (merged) {
                std::replace(group.begin(), group.end(), y, x);
                --components;
            }
            int expected = 0;
            for (int j = 0; j < n; ++j) {
                assert(dsu.leader(j) == group[j]);
                if (group[j] == x) expected += j + 1;
            }
            assert(sum[x] == expected && dsu.count() == components);
        }
    }
}
