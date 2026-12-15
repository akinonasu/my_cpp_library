#include "graph/bfs.hpp"
#include "graph/min_cost_flow.hpp"

#include <iostream>
#include <vector>

long solve(const std::vector<std::vector<int>>& g) {
    // 入出次数をそろえるだけでは、始点から到達不能な閉路を排除できない。
    for (int d : bfs(g, 0))
        if (d == -1) return -1;

    int n = int(g.size());
    int finish = n, source = n + 1, sink = n + 2;
    MinCostFlow flow(n + 3);

    // 全辺を 1 回ずつ通す。追加で必要な流出量 - 流入量は、入次数 - 出次数に始点の 1 を足したもの。
    std::vector<int> balance(n, -2);
    ++balance[0];
    for (const auto& edges : g)
        for (int v : edges) ++balance[v];

    int need = 0;
    for (int u = 0; u < n; ++u) {
        if (balance[u] > 0) {
            flow.add_edge(source, u, balance[u], 0);
            need += balance[u];
        }
        if (balance[u] < 0) flow.add_edge(u, sink, -balance[u], 0);
        // どこか 1 頂点から仮の終点へ抜けることで、歩道の終点を自由に選べる。
        flow.add_edge(u, finish, 1, 0);
    }
    flow.add_edge(finish, sink, 1, 0);
    for (int u = 0; u < n; ++u)
        for (int v : g[u]) flow.add_edge(u, v, need, 1);

    // 必要量を流せれば、重複分も含めた全辺をオイラー路でたどれる。
    auto [sent, cost] = flow.flow(source, sink, need);
    return sent == need ? 2 * n + cost : -1;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<std::vector<int>> g(n, std::vector<int>(2));
        for (auto& edges : g)
            for (int& v : edges) {
                std::cin >> v;
                --v;
            }
        std::cout << solve(g) << '\n';
    }
}
