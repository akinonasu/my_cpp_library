#include "graph/structure/dominator_tree.hpp"
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 頂点を 1 つずつ除去し、到達できなくなるかを調べる。
std::vector<int> brute(const Graph& g, int s) {
    int n = int(g.size());
    auto reach = [&](int skip) {
        std::vector<int> seen(n), q;
        if (s != skip) {
            seen[s] = 1;
            q.push_back(s);
        }
        for (int h = 0; h < int(q.size()); ++h)
            for (int v : g[q[h]])
                if (v != skip && !seen[v]) {
                    seen[v] = 1;
                    q.push_back(v);
                }
        return seen;
    };
    auto active = reach(-1);
    Graph without(n);
    for (int u = 0; u < n; ++u) without[u] = reach(u);
    std::vector<int> ans(n, -1);
    ans[s] = s;
    for (int v = 0; v < n; ++v) {
        if (v == s || !active[v]) continue;
        // v の真の支配点のうち、他の真の支配点全てに支配されるものを取る。
        for (int u = 0; u < n; ++u) {
            if (u == v || without[u][v]) continue;
            bool ok = true;
            for (int x = 0; x < n; ++x)
                if (x != v && !without[x][v] && without[x][u]) ok = false;
            if (ok) {
                assert(ans[v] == -1);
                ans[v] = u;
            }
        }
        assert(ans[v] != -1);
    }
    return ans;
}

int main() {
    assert(dominator_tree({}, 0).empty());
    assert(dominator_tree({{0, 0}}, 0) == std::vector<int>{0});
    Graph example{{1, 2}, {3, 3}, {3}, {1, 4}, {}, {4}};
    assert((dominator_tree(example, 0) == std::vector<int>{0, 0, 0, 0, 3, -1}));

    for (int n = 1; n <= 4; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1))); ++mask) {
            Graph g(n);
            int k = 0;
            for (int u = 0; u < n; ++u)
                for (int v = 0; v < n; ++v)
                    if (u != v && (mask >> k++ & 1)) g[u].push_back(v);
            for (int s = 0; s < n; ++s) assert(dominator_tree(g, s) == brute(g, s));
        }
    }
    std::mt19937 rng(42014);
    for (int rep = 0; rep < 3000; ++rep) {
        int n = 1 + int(rng() % 15);
        Graph g(n);
        int m = int(rng() % (n * n + 1));
        for (int i = 0; i < m; ++i) {
            int u = int(rng() % n), v = int(rng() % n);
            g[u].push_back(v);
        }
        int s = int(rng() % n);
        assert(dominator_tree(g, s) == brute(g, s));
    }

    int n = 200000;
    Graph g(n);
    for (int i = 1; i < n; ++i) g[i - 1].push_back(i);
    g[n - 1].push_back(1);  // 長い祖先パスの圧縮
    auto ans = dominator_tree(g, 0);
    assert(ans[0] == 0);
    for (int i = 1; i < n; ++i) assert(ans[i] == i - 1);
}
