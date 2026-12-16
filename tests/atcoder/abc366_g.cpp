#include "math/solve_gf2.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::string> adj(n, std::string(n, '0'));
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u - 1][v - 1] = adj[v - 1][u - 1] = '1';
    }

    // 各ビットは隣接行列を係数とする同次方程式の解。基底は高々 n 本なので 60 ビットに収まる。
    auto space = solve_gf2_space(n, adj, std::vector<int>(n));
    std::vector<long> ans(n);
    for (int bit = 0; bit < int(space.basis.size()); ++bit) {
        for (int i = 0; i < n; ++i) {
            if (space.basis[bit][i] == '1') ans[i] |= 1L << bit;
        }
    }

    // 全ての基底で 0 の頂点は、どの解を組み合わせても正の値にできない。
    for (long x : ans) {
        if (x == 0) {
            std::cout << "No\n";
            return 0;
        }
    }
    std::cout << "Yes\n";
    for (int i = 0; i < n; ++i) std::cout << ans[i] << (i + 1 == n ? '\n' : ' ');
}
