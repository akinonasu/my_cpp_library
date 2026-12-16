#include "data_structure/unionfind/unionfind.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    WeightedUnionFind<long> uf(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long w;
        std::cin >> u >> v >> w;
        // x[v] - x[u] = w。全ての制約が矛盾しないことは保証されている。
        uf.merge(u - 1, v - 1, w);
    }

    // 連結成分ごとに根の値を 0 とすれば、根からの差分がそのまま答えになる。
    for (int i = 0; i < n; ++i) {
        if (i) std::cout << ' ';
        std::cout << uf.weight(i);
    }
    std::cout << '\n';
}
