#include "graph/tree_dp.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        std::cin >> a >> b;
        g[a - 1].push_back(b - 1);
        g[b - 1].push_back(a - 1);
    }
    std::vector<long> c(n);
    for (long& x : c) std::cin >> x;

    struct State {
        long weight, cost;
    };
    auto empty = [] { return State{0, 0}; };
    auto merge = [](State a, State b) { return State{a.weight + b.weight, a.cost + b.cost}; };
    // 辺を 1 本通ると、部分木の全頂点が 1 ずつ遠くなる。
    auto put_edge = [](State a, int, int) { return State{a.weight, a.cost + a.weight}; };
    auto put_vertex = [&](State a, int v) { return State{a.weight + c[v], a.cost}; };
    auto dp = rerooting(g, empty, merge, put_edge, put_vertex);
    long ans = dp[0].cost;
    for (auto state : dp) ans = std::min(ans, state.cost);
    std::cout << ans << '\n';
}
