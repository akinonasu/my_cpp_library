#include "graph/count_directed_euler_trails.hpp"

#include <cassert>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 辺を 1 本ずつ区別して、各始点から全ての辿り方を列挙する。
void check(const Graph& g, int m) {
    int n = int(g.size());
    for (int s = 0; s < n; ++s) {
        std::vector<int> count(n);
        auto walk = [&](auto&& self, int v, int used) -> void {
            if (used == (1 << m) - 1) {
                ++count[v];
                return;
            }
            int id = 0;
            for (int u = 0; u < n; ++u) {
                for (int w : g[u]) {
                    if (u == v && !(used >> id & 1)) self(self, w, used | (1 << id));
                    ++id;
                }
            }
        };
        walk(walk, s, 0);
        for (int t = 0; t < n; ++t) {
            assert(count_directed_euler_trails(g, s, t) == count[t]);
            assert(count_directed_euler_trails<StaticModInt<2>>(g, s, t) == count[t]);
        }
    }
}

// 自己ループ・多重辺を含む m 本以下の全グラフ。辺の追加順は辞書順に限定する。
void enumerate(int n, int m) {
    Graph g(n);
    auto dfs = [&](auto&& self, int first, int used) -> void {
        check(g, used);
        if (used == m) return;
        for (int e = first; e < n * n; ++e) {
            g[e / n].push_back(e % n);
            self(self, e, used + 1);
            g[e / n].pop_back();
        }
    };
    dfs(dfs, 0, 0);
}

int main() {
    assert(count_directed_euler_trails({{}}, 0, 0) == 1);
    assert(count_directed_euler_trails({{}, {}}, 0, 1) == 0);
    assert(count_directed_euler_trails({{0, 0, 0}}, 0, 0) == 6);
    assert(count_directed_euler_trails({{1, 1}, {0, 0}}, 0, 0) == 4);
    assert(count_directed_euler_trails({{1, 1}, {0}}, 0, 1) == 2);
    assert(count_directed_euler_trails({{1}, {}, {2}}, 0, 1) == 0);

    enumerate(3, 6);
    enumerate(4, 4);

    // 孤立点を行列に含めない。
    Graph g(100000);
    g.back() = {0, 99999};
    assert(count_directed_euler_trails(g, 99999, 0) == 1);
    assert(count_directed_euler_trails(g, 1, 1) == 0);
}
