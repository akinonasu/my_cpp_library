#include "graph/dag/dag_longest_paths.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

int main() {
    assert(dag_longest_paths({}, 0).acyclic);
    assert(!dag_longest_paths({{{0, -1}}}, 0).acyclic);
    assert(!dag_longest_paths({{}, {{2, 3}}, {{1, 4}}}, 0).acyclic);
    const long m = std::numeric_limits<long>::max(), mn = std::numeric_limits<long>::min();
    assert(dag_longest_paths({{{1, m}}, {{2, m}}, {}}, 0).dist[2] == __int128_t(m) * 2);
    assert(dag_longest_paths({{{1, mn}}, {{2, mn}}, {}}, 0).dist[2] == __int128_t(mn) * 2);
    std::mt19937 rng(41265);
    for (int rep = 0; rep < 3000; ++rep) {
        int n = int(rng() % 10) + 1, s = int(rng() % n);
        std::vector<std::vector<std::pair<int, long>>> g(n);
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        std::shuffle(order.begin(), order.end(), rng);
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) {
                for (int k = 0; k < 2; ++k)
                    if (rng() % 4 == 0) {
                        g[order[i]].push_back({order[j], long(rng() % 33) - 16});
                    }
            }
        std::vector<char> reach(n);
        std::vector<long> dist(n);
        auto visit = [&](auto&& self, int v, long cost) -> void {
            if (!reach[v] || dist[v] < cost) dist[v] = cost;
            reach[v] = true;
            for (auto [to, w] : g[v]) self(self, to, cost + w);
        };
        visit(visit, s, 0);
        auto h = dag_longest_paths(g, s);
        assert(h.acyclic && h.reachable == reach);
        for (int i = 0; i < n; ++i) {
            assert(h.dist[i] == dist[i]);
            if (!reach[i] || i == s) {
                assert(h.parent[i] == -1);
                continue;
            }
            assert(0 <= h.parent[i] && h.parent[i] < n);
            int p = h.parent[i];
            assert(reach[p]);
            assert(std::ranges::any_of(g[p], [&](auto e) { return e.first == i && h.dist[p] + e.second == h.dist[i]; }));
        }
    }
}
