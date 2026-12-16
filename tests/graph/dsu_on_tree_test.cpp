#include "graph/dsu_on_tree.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

void check(const std::vector<std::vector<int>>& g, int root) {
    int n = int(g.size());
    // 幅優先で親を求め、各頂点から根までの全ての祖先にその頂点を登録する。
    std::vector<std::vector<char>> expected(n, std::vector<char>(n));
    std::vector<int> parent(n, -1), order;
    if (n > 0) order.push_back(root);
    for (int i = 0; i < n; ++i) {
        int v = order[i];
        for (int u = v; u != -1; u = parent[u]) expected[u][v] = 1;
        for (int u : g[v]) {
            if (u == parent[v]) continue;
            parent[u] = v;
            order.push_back(u);
        }
    }

    std::vector<char> active(n), seen(n);
    int size = 0;
    bool clearing = false;
    auto add = [&](int v) {
        assert(!clearing && 0 <= v && v < n && !active[v]);
        active[v] = 1;
        ++size;
    };
    auto remove = [&](int v) {
        assert(0 <= v && v < n && active[v]);
        active[v] = 0;
        --size;
        clearing = size > 0;
    };
    auto report = [&](int v) {
        assert(!clearing && 0 <= v && v < n && !seen[v]);
        assert(active == expected[v]);
        seen[v] = 1;
    };
    dsu_on_tree(g, add, remove, report, root);
    assert(size == 0);
    for (char visited : seen) assert(visited);
}

void check_large(bool star) {
    int n = 200000;
    std::vector<std::vector<int>> g(n);
    for (int v = 1; v < n; ++v) {
        int u = star ? 0 : v - 1;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int size = 0, adds = 0, reports = 0;
    auto add = [&](int) {
        ++size;
        ++adds;
    };
    auto remove = [&](int) { --size; };
    dsu_on_tree(g, add, remove, [&](int v) {
        assert(size == (star && v != 0 ? 1 : n - v));
        ++reports;
    });
    assert(size == 0 && reports == n && adds <= 2 * n);
}

int main() {
    check({}, 0);
    check({{}}, 0);
    check({{1, 2}, {0}, {0, 3, 4}, {2}, {2}}, 4);

    std::mt19937 rng(600);
    for (int rep = 0; rep < 600; ++rep) {
        int n = 1 + rep % 60;
        std::vector<std::vector<int>> g(n);
        for (int v = 1; v < n; ++v) {
            int u = int(rng() % v);
            g[v].push_back(u);
            g[u].push_back(v);
        }
        for (auto& adj : g) std::shuffle(adj.begin(), adj.end(), rng);
        check(g, int(rng() % n));
    }
    check_large(false);
    check_large(true);
}
