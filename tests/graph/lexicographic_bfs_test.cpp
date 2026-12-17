#include "graph/lexicographic_bfs.hpp"

#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<std::pair<int, int>>>;

void check(const Graph& g, int start) {
    int n = int(g.size());
    // 小さいグラフの単純パスを列挙し、ラベル列そのものを比較する。
    std::vector<int> dist(n, -1), path;
    std::vector<std::vector<int>> best(n);
    std::vector<char> used(n);
    auto dfs = [&](auto& self, int v) -> void {
        int d = int(path.size());
        if (dist[v] == -1 || d < dist[v] || (d == dist[v] && path < best[v])) {
            dist[v] = d;
            best[v] = path;
        }
        used[v] = true;
        for (auto [u, label] : g[v]) {
            if (used[u]) continue;
            path.push_back(label);
            self(self, u);
            path.pop_back();
        }
        used[v] = false;
    };
    dfs(dfs, start);

    auto [d, p, e, order] = lexicographic_bfs(g, start);
    assert(d == dist);
    std::vector<std::vector<int>> got(n);
    int prev = -1;
    for (int v : order) {
        assert(0 <= v && v < n && !used[v]);
        if (v != start) {
            assert(0 <= p[v] && p[v] < n && used[p[v]]);
            assert(0 <= e[v] && e[v] < int(g[p[v]].size()));
            auto [to, label] = g[p[v]][e[v]];
            assert(to == v);
            got[v] = got[p[v]];
            got[v].push_back(label);
        }
        assert(got[v] == best[v]);
        if (prev != -1) assert(d[prev] < d[v] || (d[prev] == d[v] && got[prev] <= got[v]));
        used[v] = true;
        prev = v;
    }
    for (int v = 0; v < n; ++v) {
        assert(bool(used[v]) == (dist[v] != -1));
        if (dist[v] <= 0) assert(p[v] == -1 && e[v] == -1);
    }
}

int main() {
    check(Graph(1), 0);
    // 同じ列に到達する 2 頂点。親の処理順より次の辺のラベルを優先する。
    check({{{1, 1}, {2, 1}}, {{3, 8}, {4, 2}}, {{3, 5}, {4, 7}}, {}, {}, {}}, 0);
    check({{{0, -9}, {1, 5}, {1, -3}, {2, 9}}, {{2, -9}}, {}}, 0);

    std::mt19937 rng(481);
    for (int t = 0; t < 2000; ++t) {
        int n = 1 + rng() % 7;
        Graph g(n);
        int m = rng() % 17;
        while (m--) g[rng() % n].emplace_back(rng() % n, int(rng() % 5) - 2);
        check(g, rng() % n);
    }

    // ラベルに算術演算・等号・デフォルト構築を要求しない。
    struct Label {
        explicit Label(int value) : x(value) {}
        int x;
        bool operator<(const Label& other) const { return x < other.x; }
    };
    std::vector<std::vector<std::pair<int, Label>>> g(2);
    g[0] = {{1, Label(3)}, {1, Label(1)}};
    assert(lexicographic_bfs(g, 0).parent_edge[1] == 1);
}
