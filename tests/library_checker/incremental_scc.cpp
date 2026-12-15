#include "graph/incremental_scc.hpp"
#include "data_structure/unionfind/unionfind.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long> sum(n);
    for (long& x : sum) std::cin >> x;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;

    // 閉路に入った辺の両端を、その時刻順に併合すると各時刻の強連結成分が得られる。
    auto time = incremental_scc(n, edges);
    std::vector<int> head(m, -1), next(m);
    for (int i = 0; i < m; ++i) {
        if (time[i] == -1) continue;
        next[i] = head[time[i]];
        head[time[i]] = i;
    }
    constexpr long mod = 998244353;
    UnionFind uf(n);
    long ans = 0;
    for (int t = 0; t < m; ++t) {
        for (int i = head[t]; i != -1; i = next[i]) {
            auto [u, v] = edges[i];
            int x = uf.leader(u), y = uf.leader(v);
            if (!uf.merge(x, y)) continue;
            ans = (ans + sum[x] * sum[y]) % mod;
            sum[uf.leader(x)] = (sum[x] + sum[y]) % mod;
        }
        std::cout << ans << '\n';
    }
}
