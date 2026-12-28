#include "graph/incremental_reachability.hpp"

#include <algorithm>
#include <cassert>
#include <queue>
#include <random>
#include <vector>

int main() {
    IncrementalReachability empty(0);
    assert(empty.size() == 0 && empty.count() == 0 && empty.order().empty());
    assert(IncrementalReachability(std::vector<std::vector<int>>{}).size() == 0);

    IncrementalReachability initial(std::vector<std::vector<int>>{{2, 1, 2}, {}, {3}, {3}});
    initial.add_source(0);
    assert((initial.order() == std::vector<int>{0, 2, 1, 3}));

    IncrementalReachability g(6);
    g.add_edge(2, 3);
    g.add_edge(3, 2);
    g.add_edge(2, 3);
    g.add_edge(5, 5);
    assert(g.count() == 0);
    g.add_source(0);
    g.add_source(5);
    int first = g.count();
    g.add_edge(0, 2);
    g.add_edge(0, 2);
    g.add_source(3);
    assert(first == 2 && (g.order() == std::vector<int>{0, 5, 2, 3}));
    assert(g.reachable(3) && !g.reachable(1));
    g.dump();

    // 追加のたびに多始点 BFS をやり直し、到達集合と既存の順序が保たれることを確認する。
    std::mt19937 rng(446);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + int(rng() % 25);
        std::vector<std::vector<int>> adj(n);
        for (int i = 0; i < t % n; ++i) adj[rng() % n].push_back(rng() % n);
        IncrementalReachability reach(adj);
        assert(reach.size() == n && reach.count() == 0);
        std::vector<int> sources;
        for (int q = 0; q < 80; ++q) {
            auto old = reach.order();
            int u = int(rng() % n), v = int(rng() % n);
            if (rng() % 8 == 0) {
                sources.push_back(u);
                reach.add_source(u);
            } else {
                adj[u].push_back(v);
                reach.add_edge(u, v);
            }

            std::vector<bool> seen(n);
            std::queue<int> que;
            for (int s : sources) que.push(s);
            while (!que.empty()) {
                int x = que.front();
                que.pop();
                if (seen[x]) continue;
                seen[x] = true;
                for (int y : adj[x]) que.push(y);
            }
            for (int x = 0; x < n; ++x) assert(reach.reachable(x) == seen[x]);
            assert(reach.count() == std::count(seen.begin(), seen.end(), true));
            assert(old.size() <= reach.order().size());
            assert(std::equal(old.begin(), old.end(), reach.order().begin()));
            for (int x : reach.order()) {
                assert(seen[x]);
                seen[x] = false;
            }
        }
    }
}
