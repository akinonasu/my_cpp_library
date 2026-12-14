#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;

    // 行列木定理で全域木を数える。第 0 行を単位ベクトルにして余因子を求める。
    // 多重辺は本数分だけ加算され、自己ループの寄与は相殺される。
    Matrix<mint> lap(n, n);
    auto add = [&](int u, int v) {
        if (u == 0) return;
        ++lap[u][u];
        --lap[u][v];
    };
    lap[0][0] = 1;
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    std::cout << lap.det() << '\n';
}
