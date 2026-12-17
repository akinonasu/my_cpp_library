#include "data_structure/unionfind/range_parallel_unionfind.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <vector>

int main() {
    RangeParallelUnionFind empty(0);
    assert(empty.merge(0, 0, 0) == 0 && empty.count() == 0 && empty.groups().empty());
    RangeParallelUnionFind uf(7);
    assert(uf.merge(0, 7, 0) == 0 && uf.merge(0, 0, 7) == 0);
    assert(uf.merge(0, 2, 5) == 5);
    assert(uf.merge(2, 0, 5) == 0 && uf.count() == 2);
    assert(uf.size(4) == 4 && uf.size(5) == 3 && !uf.same(0, 1));
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    uf.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[0 2 4 6]\n[1 3 5]\n");
#else
    assert(out.str().empty());
#endif

    // 成分番号を直接書き換える方法と比較。各併合直後の通知で更新した成分和も照合する。
    std::mt19937 rng(349);
    for (int trial = 0; trial < 500; ++trial) {
        int n = 1 + int(rng() % 48);
        RangeParallelUnionFind dsu(n);
        std::vector<int> group(n), sum(n);
        std::iota(group.begin(), group.end(), 0);
        std::iota(sum.begin(), sum.end(), 1);
        int components = n;
        for (int t = 0; t < 60; ++t) {
            int len = rng() % (n + 1);
            int a = rng() % (n - len + 1), b = rng() % (n - len + 1);
            int expected = 0;
            for (int j = 0; j < len; ++j) {
                int x = group[a + j], y = group[b + j];
                if (x == y) continue;
                std::replace(group.begin(), group.end(), y, x);
                ++expected;
            }
            int notified = 0;
            int merged = dsu.merge_with(a, b, len, [&](int root, int absorbed) {
                ++notified;
                assert(root != absorbed && dsu.leader(absorbed) == root);
                assert(dsu.count() == components - notified);
                sum[root] += sum[absorbed];
            });
            components -= expected;
            assert(merged == expected && notified == expected && dsu.count() == components);
            std::vector<int> sizes(n), sums(n);
            for (int i = 0; i < n; ++i) {
                ++sizes[group[i]];
                sums[group[i]] += i + 1;
            }
            for (int i = 0; i < n; ++i) {
                assert(dsu.same(i, group[i]) && dsu.size(i) == sizes[group[i]]);
                assert(sum[dsu.leader(i)] == sums[group[i]]);
            }
        }
        auto groups = dsu.groups();
        assert(int(groups.size()) == components);
        for (const auto& g : groups) {
            assert(!g.empty() && int(g.size()) == dsu.size(g[0]));
            for (int v : g) assert(group[v] == group[g[0]]);
        }
    }
}
