#include "graph/dag_longest_paths.hpp"

#include <algorithm>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        std::vector<std::tuple<long, int, int>> edges(m);
        for (auto& [c, u, v] : edges) {
            std::cin >> u >> v >> c;
            --u;
            --v;
        }
        std::sort(edges.begin(), edges.end());

        // どの頂点からも出発できるので、重み 0 の初期状態は全頂点で共有する。
        std::vector<std::vector<std::pair<int, long>>> g(1);
        std::vector<int> before(n), after(n);
        std::vector<long> last(n);
        for (auto [c, u, v] : edges) {
            // 各端点に重み c の処理後の状態を 1 つだけ作り、辺を使わない遷移も張る。
            for (int x : {u, v}) {
                if (last[x] == c) continue;
                last[x] = c;
                before[x] = after[x];
                after[x] = int(g.size());
                g.emplace_back();
                g[before[x]].emplace_back(after[x], 0);
            }
            // 必ず処理前から処理後へ移動し、同じ重みの辺を続けて通れないようにする。
            g[before[u]].emplace_back(after[v], c);
            g[before[v]].emplace_back(after[u], c);
        }
        auto res = dag_longest_paths(g, 0);
        std::cout << long(*std::max_element(res.dist.begin(), res.dist.end())) << '\n';
    }
}
