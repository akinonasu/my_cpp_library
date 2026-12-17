#include "graph/incremental_reachability.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, int>>> activate(n);
    std::vector<int> first(n, n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        activate[std::max(u, v)].emplace_back(u, v);
        first[v] = std::min(first[v], u);
    }

    // [0,k] の全頂点に届くなら、外へ出る辺の行先だけを削除すればよい。
    // 行先 v は first[v] <= k < v の間だけ、辺が何本あっても 1 回数える。
    std::vector<int> diff(n);
    for (int v = 0; v < n; ++v) {
        if (first[v] >= v) continue;
        ++diff[first[v]];
        --diff[v];
    }

    IncrementalReachability reach(n);
    reach.add_source(0);
    int erase = 0;
    for (int k = 0; k < n; ++k) {
        // 外の頂点を経由できないので、両端が [0,k] に揃った辺だけを使う。
        for (auto [u, v] : activate[k]) reach.add_edge(u, v);
        erase += diff[k];
        std::cout << (reach.count() == k + 1 ? erase : -1) << '\n';
    }
}
