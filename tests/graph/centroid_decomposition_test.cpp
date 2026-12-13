#include "graph/tree/centroid_decomposition.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

void add_edge(Graph& g, int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

// 各頂点について、自分より浅い重心を除いた森の連結成分を直接調べる。
void check(const Graph& g) {
    int n = int(g.size());
    auto [parent, depth, size] = centroid_decomposition(g);
    assert(int(parent.size()) == n && int(depth.size()) == n && int(size.size()) == n);
    for (int c = 0; c < n; ++c) {
        assert(0 <= depth[c] && depth[c] < n);
        std::vector<char> seen(n);
        seen[c] = 1;
        int total = 1, largest = 0, p = -1;
        auto boundary = [&](int u) {
            if (p == -1 || depth[u] > depth[p]) p = u;
        };
        for (int v : g[c]) {
            if (depth[v] < depth[c]) {
                boundary(v);
                continue;
            }
            std::vector<int> q{v};
            seen[v] = 1;
            for (int i = 0; i < int(q.size()); ++i) {
                int u = q[i];
                assert(depth[u] > depth[c]);
                for (int w : g[u]) {
                    if (seen[w]) continue;
                    if (depth[w] < depth[c]) boundary(w);
                    else {
                        seen[w] = 1;
                        q.push_back(w);
                    }
                }
            }
            largest = std::max(largest, int(q.size()));
            total += int(q.size());
        }
        assert(total == size[c] && largest <= total / 2);
        assert(p == parent[c]);
        assert(depth[c] == (p == -1 ? 0 : depth[p] + 1));
    }
}

int main() {
    check({});
    check(Graph(1));
    check(Graph(10));
    check({{1}, {0, 2}, {1, 3}, {2}, {5}, {4}, {}});
    std::mt19937 rng(7315);
    for (int t = 0; t < 3000; ++t) {
        int n = 1 + int(rng() % 60);
        Graph g(n);
        for (int v = 1; v < n; ++v)
            if (t % 2 == 0 || rng() % 4 != 0) add_edge(g, int(rng() % v), v);
        for (auto& row : g) std::shuffle(row.begin(), row.end(), rng);
        check(g);
    }

    constexpr int n = 200000;
    Graph chain(n);
    for (int v = 1; v < n; ++v) add_edge(chain, v - 1, v);
    auto [parent, depth, size] = centroid_decomposition(chain);
    assert(std::count(parent.begin(), parent.end(), -1) == 1);
    for (int i = 0; i < n; ++i) {
        assert(0 <= depth[i] && depth[i] <= 17);
        if (parent[i] == -1) assert(size[i] == n && (i == n / 2 || i == n / 2 - 1));
        else assert(size[i] <= size[parent[i]] / 2);
    }
}
