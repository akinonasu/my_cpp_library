#include "graph/shortest_path/k_shortest_walk.hpp"

#include <cassert>
#include <functional>
#include <limits>
#include <queue>
#include <random>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<std::pair<int, long>>>;

std::vector<long> brute(const Graph& g, int s, int t, int k) {
    using State = std::pair<long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    std::vector<int> count(g.size());
    std::vector<long> ans;
    pq.emplace(0, s);
    while (int(ans.size()) < k && !pq.empty()) {
        auto [cost, u] = pq.top();
        pq.pop();
        if (count[u] == k) continue;
        ++count[u];
        if (u == t) ans.push_back(cost);
        for (auto [v, w] : g[u]) pq.emplace(cost + w, v);
    }
    return ans;
}

int main() {
    constexpr long mx = std::numeric_limits<long>::max();
    assert(k_shortest_walk(Graph(1), 0, 0, 0).empty());
    assert(k_shortest_walk(Graph(2), 0, 1, 2).empty());
    assert(k_shortest_walk(Graph(1), 0, 0, 2) == std::vector<long>{0});
    assert(k_shortest_walk(Graph{{{1, 8}, {1, 8}, {1, 9}}, {}}, 0, 1, 5) == (std::vector<long>{8, 8, 9}));
    assert(k_shortest_walk(Graph{{{1, 0}}, {{0, 0}}}, 0, 1, 20) == std::vector<long>(20));
    assert(k_shortest_walk(Graph{{{1, 4}}, {{0, 2}}}, 1, 1, 3) == (std::vector<long>{0, 6, 12}));
    assert(k_shortest_walk(Graph{{{1, mx}}, {{1, mx}}}, 0, 1, 1) == std::vector<long>{mx});
    assert(k_shortest_walk(Graph{{{1, mx}, {2, 1}}, {{2, mx}}, {}}, 0, 2, 1) == std::vector<long>{1});
    assert(k_shortest_walk(Graph{{{1, mx}, {2, 1}, {2, 2}}, {{2, mx}}, {}}, 0, 2, 2) == (std::vector<long>{1, 2}));
    assert(k_shortest_walk(Graph{{{2, mx}, {2, 0}}, {}, {}}, 0, 2, 2) == (std::vector<long>{0, mx}));
    assert(k_shortest_walk(Graph{{{1, 1}, {2, 0}}, {}, {{2, 0}}}, 0, 1, 20) == std::vector<long>{1});

    std::mt19937 rng(71234);
    for (int trial = 0; trial < 5000; ++trial) {
        int n = 1 + rng() % 9, m = rng() % 37, k = rng() % 51;
        Graph g(n);
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            if (trial % 2 && u >= v) continue;
            g[u].emplace_back(v, rng() % 8);
        }
        int s = rng() % n, t = rng() % n;
        assert(k_shortest_walk(g, s, t, k) == brute(g, s, t, k));
    }

    constexpr int n = 100000, k = 100000;
    Graph chain(n);
    for (int v = 0; v + 1 < n; ++v) {
        chain[v].emplace_back(v + 1, 1);
        chain[v].emplace_back(v, 2 * k);
    }
    chain.back().emplace_back(n - 1, 2);
    auto ans = k_shortest_walk(chain, 0, n - 1, k);
    assert(int(ans.size()) == k);
    for (int i = 0; i < k; ++i) assert(ans[i] == n - 1 + 2L * i);
}
