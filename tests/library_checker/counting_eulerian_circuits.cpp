#include "math/combination.hpp"
#include "math/matrix.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;

    // 辺 0 の始点を根とする。根に向かう有向全域木を数えるため、出次数側のラプラシアンを作る。
    int root = -1;
    Matrix<mint> lap(n, n);
    std::vector<int> in(n), out(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        if (i == 0) root = u;
        ++out[u];
        ++in[v];
        if (u == root) continue;
        ++lap[u][u];
        --lap[u][v];
    }
    if (in != out) {
        std::cout << 0 << '\n';
        return 0;
    }

    // BEST 定理。根と孤立点の行を単位ベクトルにして、残りの主小行列式を求める。
    Combination<mint> comb(m);
    mint ways = 1;
    for (int v = 0; v < n; ++v) {
        if (v == root || out[v] == 0) lap[v][v] = 1;
        if (out[v] > 0) ways *= comb.fact(out[v] - 1);
    }
    std::cout << lap.det() * ways << '\n';
}
