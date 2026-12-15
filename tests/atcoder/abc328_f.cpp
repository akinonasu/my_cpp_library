#include "data_structure/unionfind/unionfind.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    WeightedUnionFind<long> uf(n);
    bool first = true;
    for (int i = 1; i <= q; ++i) {
        int a, b;
        long d;
        std::cin >> a >> b >> d;
        // merge(u, v, d) は X[v] - X[u] = d を課すので、b, a の順で渡す。
        // すでに同じ成分でも、矛盾しない制約なら true になり採用できる。
        if (!uf.merge(b - 1, a - 1, d)) continue;
        if (!first) std::cout << ' ';
        std::cout << i;
        first = false;
    }
    std::cout << '\n';
}
