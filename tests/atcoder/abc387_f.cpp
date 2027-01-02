#include "algorithm/prefix_sums.hpp"
#include "graph/scc.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    StronglyConnectedComponents scc(n);
    for (int u = 0; u < n; ++u) {
        int v;
        std::cin >> v;
        scc.add_edge(u, v - 1);
    }
    auto dag = scc.build_dag();
    int k = int(dag.size());
    std::vector<std::vector<mint>> dp(k, std::vector<mint>(m, 1));
    mint ans = 1;
    // 閉路内はすべて同値。縮約グラフは出次数1以下で、成分IDはトポロジカル順。
    for (int u = 0; u < k; ++u) {
        auto p = prefix_sums<mint>(dp[u]);
        if (dag[u].empty()) {
            ans *= p.back();
        } else {
            int parent = dag[u][0];
            // 親の値 j+1 以下の子の値を全部足して、別の子と掛け合わせる。
            for (int j = 0; j < m; ++j) dp[parent][j] *= p[j + 1];
        }
    }
    std::cout << ans.val() << '\n';
}
