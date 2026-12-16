#include "data_structure/unionfind/merge_history_tree.hpp"
#include "graph/parent_tree.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <limits>
#include <random>
#include <sstream>
#include <vector>

int main() {
    MergeHistoryTree empty(0);
    assert(empty.node_count() == 0 && empty.roots().empty() && empty.parents().empty());

    MergeHistoryTree h(4);
    int first = h.merge(1, 2, 4);
    int second = h.merge(0, 1, 9);
    assert(first == 4 && second == 5 && h.merge(0, 2) == -1);
    assert(h.children(second)[0] == 0 && h.children(second)[1] == first);
    assert((h.roots() == std::vector<int>{3, 5}));
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    h.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[0 1 2]\n[3]\n4: 1 2 (4)\n5: 0 4 (9)\n");
#else
    assert(out.str().empty());
#endif
    Tree forest(h.parents());
    assert(h.weight(forest.lca(0, 2)) == 9 && forest.lca(0, 3) == -1);

    // 各成分の頂点集合を明示的に持ち、初めて同じ集合になった時刻も記録する。
    std::mt19937 rng(314);
    for (int trial = 0; trial < 500; ++trial) {
        int n = 1 + int(rng() % 24);
        MergeHistoryTree tree(n);
        std::vector<unsigned> mask;
        std::vector<int> root(n);
        std::vector<std::vector<int>> joined(n, std::vector<int>(n, -1));
        for (int i = 0; i < n; ++i) {
            mask.push_back(1U << i);
            root[i] = joined[i][i] = i;
            assert(tree.size(i) == 1 && tree.weight(i) == 0);
            assert(tree.children(i)[0] == -1 && tree.children(i)[1] == -1);
        }
        int q = int(rng() % (4 * n));
        for (int i = 0; i < q; ++i) {
            int a = rng() % n, b = rng() % n;
            int x = root[a], y = root[b];
            long w = i % 2 ? std::numeric_limits<long>::min() + i : std::numeric_limits<long>::max() - i;
            int v = tree.merge(a, b, w);
            if (x == y) {
                assert(v == -1 && tree.node_count() == int(mask.size()));
                continue;
            }
            assert(v == int(mask.size()) && tree.weight(v) == w);
            assert(tree.children(v)[0] == x && tree.children(v)[1] == y);
            assert(tree.parent(x) == v && tree.parent(y) == v && tree.parent(v) == -1);
            mask.push_back(mask[x] | mask[y]);
            assert(tree.size(v) == std::popcount(mask[v]));
            for (int j = 0; j < n; ++j) {
                if (mask[v] >> j & 1U) root[j] = v;
                assert(root[j] == tree.root(j));
                if (!(mask[x] >> j & 1U)) continue;
                for (int k = 0; k < n; ++k) {
                    if (mask[y] >> k & 1U) joined[j][k] = joined[k][j] = v;
                }
            }
        }
        Tree t(tree.parents());
        std::sort(root.begin(), root.end());
        root.erase(std::unique(root.begin(), root.end()), root.end());
        assert(tree.roots() == root);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) assert(t.lca(i, j) == joined[i][j]);
        }
    }

    constexpr int n = 200000;
    MergeHistoryTree chain(n);
    for (int i = 1; i < n; ++i) chain.merge(i, 0);
    assert(chain.root(0) == 2 * n - 2 && chain.size(chain.root(n - 1)) == n);
}
