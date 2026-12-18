#include "data_structure/unionfind/enumerable_unionfind.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

static std::vector<int> bfs(const std::vector<std::vector<int>>& g, int start) {
    std::vector<bool> seen(g.size(), false);
    std::vector<int> vertices{start};
    seen[start] = true;
    for (int i = 0; i < int(vertices.size()); ++i) {
        for (int v : g[vertices[i]]) {
            if (seen[v]) continue;
            seen[v] = true;
            vertices.push_back(v);
        }
    }
    std::ranges::sort(vertices);
    return vertices;
}

int main() {
    assert(EnumerableUnionFind().count() == 0);
    assert(EnumerableUnionFind(0).count() == 0);
    {
        EnumerableUnionFind uf(6);
        assert(uf.merge(0, 1));
        assert(uf.merge(2, 4));
        uf.dump();

        auto snapshot = uf.members(1);
        auto copy = uf;
        assert(uf.merge(1, 4));
        assert(!uf.merge(0, 2));
        assert(!uf.merge(4, 4));

        auto copied = copy.members(1);
        auto merged = uf.members(4);
        std::ranges::sort(snapshot);
        std::ranges::sort(copied);
        std::ranges::sort(merged);
        assert((snapshot == std::vector<int>{0, 1}));
        assert(copied == snapshot);
        assert((merged == std::vector<int>{0, 1, 2, 4}));
        assert(copy.count() == 4 && uf.count() == 3);
    }

    // 併合前の連結判定と併合後の列挙を、辺を直接持つグラフの BFS と比べる。
    std::mt19937 rng(728193);
    for (int trial = 0; trial < 96; ++trial) {
        int n = 1 + int(rng() % 48);
        EnumerableUnionFind uf(n);
        std::vector<std::vector<int>> g(n);
        int components = n;
        for (int step = 0; step < 140; ++step) {
            int u = int(rng() % n), v = int(rng() % n), w = int(rng() % n);
            auto old = bfs(g, u);
            bool same = std::ranges::binary_search(old, v);
            assert(uf.same(u, v) == same);
            assert((uf.leader(u) == uf.leader(v)) == same);
            assert(uf.merge(u, v) == !same);
            if (!same) {
                g[u].push_back(v);
                g[v].push_back(u);
                --components;
            }

            const auto& view = uf;
            auto actual = view.members(w);
            auto expected = bfs(g, w);
            std::ranges::sort(actual);
            assert(actual == expected);
            assert(uf.size(w) == int(expected.size()));
            assert(uf.count() == components);
        }
    }

    // 孤立点を全点走査せずに列挙でき、全点を結んだ場合も反復で一周できる。
    int n = 200000;
    EnumerableUnionFind uf(n);
    for (int i = 0; i < n; ++i) {
        auto single = uf.members(i);
        assert(single.size() == 1 && single[0] == i);
    }
    for (int i = 1; i < n; ++i) assert(uf.merge(i - 1, i));
    auto all = uf.members(n - 1);
    std::ranges::sort(all);
    assert(uf.count() == 1 && int(all.size()) == n);
    for (int i = 0; i < n; ++i) assert(all[i] == i);
}
