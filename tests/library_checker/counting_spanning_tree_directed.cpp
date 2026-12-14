#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, r;
    std::cin >> n >> m >> r;

    // 根から全頂点に到達する木を数えるので、辺 u → v は入る側の v 行に加える。
    // 根の行を単位ベクトルに置き換えると、行列式は根の余因子に等しい。
    Matrix<mint> lap(n, n);
    lap[r][r] = 1;
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        if (v == r) continue;
        ++lap[v][v];
        --lap[v][u];
    }
    std::cout << lap.det() << '\n';
}
