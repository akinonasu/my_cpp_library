#include "graph/lexicographic_bfs.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, int>>> g(n);
    while (m--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        g[a - 1].emplace_back(b - 1, c);
    }

    // 先頭に 0 が来ないので、桁数を優先してから数字列の辞書順で最小化すればよい。
    auto res = lexicographic_bfs(g, 0);
    std::vector<long> ans(n);
    for (int v : res.order) {
        if (v == 0) continue;
        int p = res.parent[v];
        int digit = g[p][res.parent_edge[v]].second;
        ans[v] = (ans[p] * 10 + digit) % 998244353;
    }
    for (int v = 1; v < n; ++v) std::cout << ans[v] << '\n';
}
